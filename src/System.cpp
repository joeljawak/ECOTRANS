#include "../include/System.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <ctime>
#include <sstream>

EcoTransSystem::EcoTransSystem() {
    registeredCustomers = FileManager::loadCustomerBinary();
}

EcoTransSystem::~EcoTransSystem() {
    FileManager::saveCustomerBinary(registeredCustomers);
    std::vector<Shipment> allShipments;
    std::queue<Shipment> tempQ = shipmentQueue;
    while (!tempQ.empty()) {
        allShipments.push_back(tempQ.front());
        tempQ.pop();
    }
    for (const auto& s : deliveredShipments) allShipments.push_back(s);
    FileManager::saveShipmentManifest(allShipments);
}

// ===== Helper: bersihkan buffer input =====
static void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// ===== Helper: format angka Rupiah tanpa scientific notation =====
static std::string formatRupiah(double amount) {
    // Gunakan long long agar tidak ada desimal/scientific notation
    long long val = static_cast<long long>(amount);
    std::string s = std::to_string(val);
    // Tambah titik ribuan: 35000 -> 35.000
    int insertPos = static_cast<int>(s.length()) - 3;
    while (insertPos > 0) {
        s.insert(insertPos, ".");
        insertPos -= 3;
    }
    return "Rp " + s;
}

// ===== Helper: trim whitespace =====
static std::string trim(std::string s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t' || s.front() == '\r'))
        s.erase(s.begin());
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r' || s.back() == '\n'))
        s.pop_back();
    return s;
}

// ===== FITUR 1: SHIPMENT ENTRY =====
void EcoTransSystem::addNewShipment() {
    std::cout << "\n========== FORM PENGIRIMAN BARU ==========" << std::endl;

    Shipment shipment = createShipmentFromInput();

    shipmentQueue.push(shipment);
    trackingMap[shipment.getReceiptNumber()] = shipment;

    std::cout << "\n[OK] Paket berhasil ditambahkan ke antrean!" << std::endl;
    std::cout << "-----------------------------------------------" << std::endl;
    std::cout << "  Nomor Resi : " << shipment.getReceiptNumber() << std::endl;
    std::cout << "  Pengirim   : " << shipment.getName() << std::endl;
    std::cout << "  Penerima   : " << shipment.getReceiverName() << std::endl;
    std::cout << "  Layanan    : " << shipment.getShippingType() << std::endl;
    std::cout << "  Biaya      : " << formatRupiah(shipment.getTotalCost()) << std::endl;
    std::cout << "  Estimasi   : " << shipment.getEstimate() << std::endl;
    std::cout << "  Status     : " << shipment.getStatusString() << std::endl;
    std::cout << "-----------------------------------------------" << std::endl;
    std::cout << "  Catat nomor resi di atas untuk tracking!" << std::endl;
}

// ===== FITUR 2: AUTO-RECEIPT =====
std::string EcoTransSystem::generateAutoReceipt() {
    Shipment temp;
    return temp.getReceiptNumber();
}

// ===== FITUR 3: TRACKING SYSTEM =====
void EcoTransSystem::trackShipment() {
    std::cout << "\n========== TRACKING PAKET ==========" << std::endl;

    clearInput();
    std::cout << "Masukkan nomor resi: ";
    std::string resiNumber;
    std::getline(std::cin, resiNumber);
    resiNumber = trim(resiNumber);

    if (resiNumber.empty()) {
        std::cout << "\n[!] Nomor resi tidak boleh kosong!" << std::endl;
        return;
    }

    auto it = trackingMap.find(resiNumber);
    if (it != trackingMap.end()) {
        std::cout << "\n[OK] Paket ditemukan!" << std::endl;
        it->second.displayDetailedInfo();
    } else {
        std::cout << "\n[!] Paket dengan nomor resi \"" << resiNumber << "\" tidak ditemukan." << std::endl;
        std::cout << "    Pastikan nomor resi sudah benar." << std::endl;
    }
}

// ===== FITUR 4: QUEUE PROCESSING =====
void EcoTransSystem::processQueue() {
    if (shipmentQueue.empty()) {
        std::cout << "\n  Antrean paket kosong!" << std::endl;
        return;
    }

    std::cout << "\n========== PROSES ANTREAN PAKET ==========" << std::endl;
    std::cout << "  Total paket di antrean: " << shipmentQueue.size() << std::endl;
    std::cout << "\n  1. Berangkatkan paket berikutnya" << std::endl;
    std::cout << "  2. Berangkatkan semua paket" << std::endl;
    std::cout << "  3. Kembali" << std::endl;
    std::cout << "\n  Pilihan: ";

    int choice;
    std::cin >> choice;

    if (choice == 1) {
        shipNextPackage();
    } else if (choice == 2) {
        int count = static_cast<int>(shipmentQueue.size());
        for (int i = 0; i < count; i++) shipNextPackage();
        std::cout << "\n[OK] Semua paket di antrean telah diberangkatkan!" << std::endl;
    }
}

void EcoTransSystem::shipNextPackage() {
    if (shipmentQueue.empty()) {
        std::cout << "\n  Antrean kosong!" << std::endl;
        return;
    }

    Shipment shipment = shipmentQueue.front();
    shipmentQueue.pop();
    shipment.updateStatus(ON_PROCESS);
    trackingMap[shipment.getReceiptNumber()] = shipment;
    deliveredShipments.push_back(shipment);

    std::cout << "\n[OK] Paket diberangkatkan!" << std::endl;
    std::cout << "  Resi  : " << shipment.getReceiptNumber() << std::endl;
    std::cout << "  Rute  : " << shipment.getOrigin() << " -> " << shipment.getDestination() << std::endl;
    std::cout << "  Status: " << shipment.getStatusString() << std::endl;
}

// ===== FITUR 5: SHIPPING REPORT =====
void EcoTransSystem::generateShippingReport() {
    std::cout << "\n========== LAPORAN PENDAPATAN PENGIRIMAN ==========" << std::endl;

    if (deliveredShipments.empty() && shipmentQueue.empty()) {
        std::cout << "  Belum ada data pengiriman." << std::endl;
        return;
    }

    int    stdCount = 0, expCount = 0, intlCount = 0;
    double stdRev   = 0, expRev   = 0, intlRev   = 0;

    for (const auto& s : deliveredShipments) {
        if      (s.getShippingType() == "Standard")      { stdCount++;  stdRev  += s.getTotalCost(); }
        else if (s.getShippingType() == "Express")       { expCount++;  expRev  += s.getTotalCost(); }
        else if (s.getShippingType() == "International") { intlCount++; intlRev += s.getTotalCost(); }
    }

    double total = stdRev + expRev + intlRev;

    std::cout << "\n  Total Paket Diproses : " << deliveredShipments.size() << std::endl;
    std::cout << "  Paket di Antrean     : " << shipmentQueue.size() << std::endl;

    std::cout << "\n  --- BREAKDOWN LAYANAN ---" << std::endl;
    std::cout << "  Standard      : " << stdCount  << " paket | " << formatRupiah(stdRev)  << std::endl;
    std::cout << "  Express       : " << expCount  << " paket | " << formatRupiah(expRev)  << std::endl;
    std::cout << "  International : " << intlCount << " paket | " << formatRupiah(intlRev) << std::endl;

    std::cout << "\n  --- TOTAL ---" << std::endl;
    std::cout << "  Total Pendapatan : " << formatRupiah(total) << std::endl;

    std::vector<Shipment> allShipments;
    std::queue<Shipment> tempQ = shipmentQueue;
    while (!tempQ.empty()) { allShipments.push_back(tempQ.front()); tempQ.pop(); }
    for (const auto& s : deliveredShipments) allShipments.push_back(s);

    if (FileManager::saveShipmentManifest(allShipments)) {
        std::cout << "\n[OK] Laporan disimpan ke data/manifest.txt" << std::endl;
    }
}

double EcoTransSystem::calculateTotalRevenue() {
    double total = 0;
    for (const auto& s : deliveredShipments) total += s.getTotalCost();
    return total;
}

// ===== REGISTER PELANGGAN =====
void EcoTransSystem::registerCustomer() {
    std::cout << "\n========== REGISTRASI PELANGGAN BARU ==========" << std::endl;

    clearInput();

    std::string id, name, phone, address, city;

    std::cout << "ID Pelanggan  : "; std::getline(std::cin, id);
    std::cout << "Nama Lengkap  : "; std::getline(std::cin, name);
    std::cout << "Nomor Telepon : "; std::getline(std::cin, phone);
    std::cout << "Alamat        : "; std::getline(std::cin, address);
    std::cout << "Kota          : "; std::getline(std::cin, city);

    for (const auto& c : registeredCustomers) {
        if (c.getCustomerId() == id) {
            std::cout << "\n[!] ID pelanggan \"" << id << "\" sudah terdaftar!" << std::endl;
            return;
        }
    }

    Customer customer(id, name, phone, address, city);
    registeredCustomers.push_back(customer);
    FileManager::saveCustomerBinary(registeredCustomers);

    std::cout << "\n[OK] Pelanggan berhasil didaftarkan!" << std::endl;
}

// ===== VIEW QUEUE =====
void EcoTransSystem::viewShipmentQueue() {
    std::cout << "\n========== ANTREAN PAKET AKTIF ==========" << std::endl;

    if (shipmentQueue.empty()) {
        std::cout << "  Tidak ada paket di antrean." << std::endl;
        return;
    }

    std::queue<Shipment> tempQ = shipmentQueue;
    int no = 1;

    std::cout << std::left
              << std::setw(4)  << "No"
              << std::setw(30) << "Nomor Resi"
              << std::setw(18) << "Pengirim"
              << std::setw(10) << "Berat"
              << std::setw(14) << "Layanan"
              << "Biaya" << std::endl;
    std::cout << std::string(88, '-') << std::endl;

    while (!tempQ.empty()) {
        const Shipment& s = tempQ.front();
        std::cout << std::left
                  << std::setw(4)  << no
                  << std::setw(30) << s.getReceiptNumber()
                  << std::setw(18) << s.getName()
                  << std::setw(10) << (std::to_string((int)s.getWeight()) + " kg")
                  << std::setw(14) << s.getShippingType()
                  << formatRupiah(s.getTotalCost()) << std::endl;
        tempQ.pop();
        no++;
    }
}

// ===== VIEW RIWAYAT =====
void EcoTransSystem::viewDeliveredShipments() {
    std::cout << "\n========== RIWAYAT PENGIRIMAN ==========" << std::endl;

    if (deliveredShipments.empty()) {
        std::cout << "  Belum ada riwayat pengiriman." << std::endl;
        return;
    }

    std::cout << std::left
              << std::setw(4)  << "No"
              << std::setw(30) << "Nomor Resi"
              << std::setw(18) << "Pengirim"
              << std::setw(14) << "Status"
              << "Biaya" << std::endl;
    std::cout << std::string(78, '-') << std::endl;

    for (size_t i = 0; i < deliveredShipments.size(); i++) {
        const Shipment& s = deliveredShipments[i];
        std::cout << std::left
                  << std::setw(4)  << (i + 1)
                  << std::setw(30) << s.getReceiptNumber()
                  << std::setw(18) << s.getName()
                  << std::setw(14) << s.getStatusString()
                  << formatRupiah(s.getTotalCost()) << std::endl;
    }
}

// ===== UPDATE STATUS =====
void EcoTransSystem::updateShipmentStatus() {
    std::cout << "\n========== UPDATE STATUS PAKET ==========" << std::endl;

    clearInput();
    std::cout << "Masukkan nomor resi: ";
    std::string resiNumber;
    std::getline(std::cin, resiNumber);
    resiNumber = trim(resiNumber);

    auto it = trackingMap.find(resiNumber);
    if (it == trackingMap.end()) {
        std::cout << "\n[!] Paket tidak ditemukan!" << std::endl;
        return;
    }

    std::cout << "\n  Status saat ini: " << it->second.getStatusString() << std::endl;
    std::cout << "  Pilih status baru:" << std::endl;
    std::cout << "  1. PENDING" << std::endl;
    std::cout << "  2. ON PROCESS" << std::endl;
    std::cout << "  3. DELIVERED" << std::endl;
    std::cout << "  Pilihan: ";

    int choice;
    std::cin >> choice;

    ShipmentStatus newStatus;
    bool valid = true;
    switch (choice) {
        case 1: newStatus = PENDING;    break;
        case 2: newStatus = ON_PROCESS; break;
        case 3: newStatus = DELIVERED;  break;
        default:
            std::cout << "\n[!] Pilihan tidak valid!" << std::endl;
            valid = false;
    }

    if (valid) {
        it->second.updateStatus(newStatus);
        for (auto& s : deliveredShipments) {
            if (s.getReceiptNumber() == resiNumber) {
                s.updateStatus(newStatus);
                break;
            }
        }
        std::cout << "\n[OK] Status diperbarui menjadi: " << it->second.getStatusString() << std::endl;
    }
}

// ===== CREATE SHIPMENT FROM INPUT =====
// PERBAIKAN UTAMA: pengirim dipilih dari daftar pelanggan terdaftar
Shipment EcoTransSystem::createShipmentFromInput() {
    std::string senderId, senderName, senderPhone, senderAddr, senderCity;
    std::string rcvName, rcvPhone, rcvAddr, rcvCity;
    double weight = 0, distance = 0;
    std::string origin, destination, serviceType;

    // ===== BAGIAN PENGIRIM: pilih dari daftar pelanggan =====
    std::cout << "\n--- DATA PENGIRIM ---" << std::endl;

    if (!registeredCustomers.empty()) {
        std::cout << "Pilih pengirim dari daftar pelanggan terdaftar:" << std::endl;
        std::cout << std::string(50, '-') << std::endl;
        for (size_t i = 0; i < registeredCustomers.size(); i++) {
            const Customer& c = registeredCustomers[i];
            std::cout << "  " << (i + 1) << ". " << c.getName()
                      << " | " << c.getPhoneNumber()
                      << " | " << c.getCity() << std::endl;
        }
        std::cout << "  " << (registeredCustomers.size() + 1) << ". Input manual (pengirim baru)" << std::endl;
        std::cout << std::string(50, '-') << std::endl;
        std::cout << "Pilihan: ";

        int pilihan;
        std::cin >> pilihan;
        clearInput();

        if (pilihan >= 1 && pilihan <= (int)registeredCustomers.size()) {
            // Ambil data dari pelanggan terdaftar
            const Customer& c = registeredCustomers[pilihan - 1];
            senderId   = c.getCustomerId();
            senderName = c.getName();
            senderPhone= c.getPhoneNumber();
            senderAddr = c.getAddress();
            senderCity = c.getCity();

            std::cout << "\n[OK] Pengirim: " << senderName << " (" << senderCity << ")" << std::endl;
        } else {
            // Input manual
            std::cout << "ID Pengirim      : "; std::getline(std::cin, senderId);
            std::cout << "Nama Pengirim    : "; std::getline(std::cin, senderName);
            std::cout << "Telepon Pengirim : "; std::getline(std::cin, senderPhone);
            std::cout << "Alamat Pengirim  : "; std::getline(std::cin, senderAddr);
            std::cout << "Kota Pengirim    : "; std::getline(std::cin, senderCity);
        }
    } else {
        // Belum ada pelanggan, langsung input manual
        std::cout << "(Belum ada pelanggan terdaftar, silakan isi manual)" << std::endl;
        clearInput();
        std::cout << "ID Pengirim      : "; std::getline(std::cin, senderId);
        std::cout << "Nama Pengirim    : "; std::getline(std::cin, senderName);
        std::cout << "Telepon Pengirim : "; std::getline(std::cin, senderPhone);
        std::cout << "Alamat Pengirim  : "; std::getline(std::cin, senderAddr);
        std::cout << "Kota Pengirim    : "; std::getline(std::cin, senderCity);
    }

    // ===== BAGIAN PENERIMA: selalu input manual =====
    std::cout << "\n--- DATA PENERIMA ---" << std::endl;
    std::cout << "Nama Penerima    : "; std::getline(std::cin, rcvName);
    std::cout << "Telepon Penerima : "; std::getline(std::cin, rcvPhone);
    std::cout << "Alamat Penerima  : "; std::getline(std::cin, rcvAddr);
    std::cout << "Kota Penerima    : "; std::getline(std::cin, rcvCity);

    // ===== DETAIL PENGIRIMAN =====
    std::cout << "\n--- DETAIL PENGIRIMAN ---" << std::endl;
    std::cout << "Kota Asal        : "; std::getline(std::cin, origin);
    std::cout << "Kota Tujuan      : "; std::getline(std::cin, destination);

    while (weight <= 0) {
        std::cout << "Berat Paket (kg) : ";
        std::cin >> weight;
        if (weight <= 0) std::cout << "  [!] Berat harus lebih dari 0!\n";
    }

    while (distance <= 0) {
        std::cout << "Jarak (km)       : ";
        std::cin >> distance;
        if (distance <= 0) std::cout << "  [!] Jarak harus lebih dari 0!\n";
    }

    std::cout << "\nPilih Jenis Layanan:" << std::endl;
    std::cout << "  1. Standard      (3-5 hari kerja)" << std::endl;
    std::cout << "  2. Express       (1-2 hari kerja)" << std::endl;
    std::cout << "  3. International (7-14 hari kerja)" << std::endl;
    std::cout << "  Pilihan: ";
    int svcChoice;
    std::cin >> svcChoice;

    switch (svcChoice) {
        case 2:  serviceType = "Express";       break;
        case 3:  serviceType = "International"; break;
        default: serviceType = "Standard";      break;
    }

    return Shipment(senderId, senderName, senderPhone, senderAddr, senderCity,
                    rcvName, rcvPhone, rcvAddr, rcvCity,
                    weight, origin, destination, serviceType, distance);
}

// ===== MENU =====
void EcoTransSystem::displayMenu() {
    std::cout << "\n";
    std::cout << "======================================" << std::endl;
    std::cout << "    ECOTRANS - LOGISTICS SYSTEM" << std::endl;
    std::cout << "    Simulasi Pengiriman Barang" << std::endl;
    std::cout << "======================================" << std::endl;
    std::cout << "  1.  Daftar Pelanggan Baru" << std::endl;
    std::cout << "  2.  Input Pengiriman Baru" << std::endl;
    std::cout << "  3.  Tracking Paket (by Resi)" << std::endl;
    std::cout << "  4.  Lihat Antrean Paket" << std::endl;
    std::cout << "  5.  Proses Pengiriman (Queue)" << std::endl;
    std::cout << "  6.  Lihat Riwayat Pengiriman" << std::endl;
    std::cout << "  7.  Update Status Paket" << std::endl;
    std::cout << "  8.  Laporan Pendapatan" << std::endl;
    std::cout << "  9.  Lihat Data Pelanggan" << std::endl;
    std::cout << "  10. Keluar" << std::endl;
    std::cout << "======================================" << std::endl;
    std::cout << "  Pilihan: ";
}

int EcoTransSystem::getMenuChoice() {
    int choice;
    if (!(std::cin >> choice)) {
        clearInput();
        return -1;
    }
    return choice;
}
