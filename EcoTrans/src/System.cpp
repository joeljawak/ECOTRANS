#include "../include/System.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>

EcoTransSystem::EcoTransSystem() {
    registeredCustomers = FileManager::loadCustomerBinary();
}

EcoTransSystem::~EcoTransSystem() {
    // Save all data sebelum program ditutup
    FileManager::saveCustomerBinary(registeredCustomers);
    FileManager::saveShipmentManifest(deliveredShipments);
}

// ===== FITUR 1: SHIPMENT ENTRY =====
void EcoTransSystem::addNewShipment() {
    std::cout << "\n========== FORM PENGIRIMAN BARU ==========" << std::endl;
    
    Shipment shipment = createShipmentFromInput();
    
    // Hitung biaya pengiriman
    shipment.calculateCost(shipment.getWeight(), shipment.getDistance());
    
    // Masukkan ke queue
    shipmentQueue.push(shipment);
    
    // Simpan ke tracking map
    trackingMap[shipment.getReceiptNumber()] = shipment;
    
    std::cout << "\n✓ Paket berhasil ditambahkan ke sistem!" << std::endl;
    std::cout << "Nomor Resi: " << shipment.getReceiptNumber() << std::endl;
    std::cout << "Biaya Pengiriman: Rp " << shipment.getTotalCost() << std::endl;
    std::cout << "Estimasi: " << shipment.getEstimate() << std::endl;
}

// ===== FITUR 2: AUTO-RECEIPT =====
std::string EcoTransSystem::generateAutoReceipt() {
    Shipment temp;
    return temp.getReceiptNumber();
}

// ===== FITUR 3: TRACKING SYSTEM =====
void EcoTransSystem::trackShipment() {
    std::string resiNumber;
    std::cout << "\n========== TRACKING PAKET ==========" << std::endl;
    std::cout << "Masukkan nomor resi: ";
    std::cin.ignore();
    std::getline(std::cin, resiNumber);
    
    if (trackingMap.find(resiNumber) != trackingMap.end()) {
        Shipment& shipment = trackingMap[resiNumber];
        std::cout << "\n✓ Paket ditemukan!" << std::endl;
        shipment.displayDetailedInfo();
    } else {
        std::cout << "\n✗ Paket dengan nomor resi " << resiNumber << " tidak ditemukan!" << std::endl;
    }
}

// ===== FITUR 4: QUEUE PROCESSING =====
void EcoTransSystem::processQueue() {
    if (shipmentQueue.empty()) {
        std::cout << "\nAntrean paket kosong!" << std::endl;
        return;
    }
    
    std::cout << "\n========== PROSES ANTREAN PAKET ==========" << std::endl;
    std::cout << "Total paket di antrean: " << shipmentQueue.size() << std::endl;
    std::cout << "\nPilihan:\n1. Berangkatkan paket berikutnya\n2. Berangkatkan semua paket\n3. Kembali\n";
    std::cout << "Pilihan: ";
    int choice;
    std::cin >> choice;
    
    if (choice == 1) {
        shipNextPackage();
    } else if (choice == 2) {
        int count = shipmentQueue.size();
        for (int i = 0; i < count; i++) {
            shipNextPackage();
        }
        std::cout << "\nSemua paket di antrean telah diberangkatkan!" << std::endl;
    }
}

void EcoTransSystem::shipNextPackage() {
    if (shipmentQueue.empty()) {
        std::cout << "\nAntrean kosong!" << std::endl;
        return;
    }
    
    Shipment& shipment = shipmentQueue.front();
    shipment.updateStatus(ON_PROCESS);
    
    std::cout << "\n✓ Paket " << shipment.getReceiptNumber() << " sedang diberangkatkan!" << std::endl;
    std::cout << "Dari: " << shipment.getOrigin() << " → " << shipment.getDestination() << std::endl;
    
    shipmentQueue.pop();
    deliveredShipments.push_back(shipment);
}

// ===== FITUR 5: SHIPPING REPORT =====
void EcoTransSystem::generateShippingReport() {
    std::cout << "\n========== LAPORAN PENDAPATAN PENGIRIMAN ==========" << std::endl;
    
    double totalRevenue = calculateTotalRevenue();
    
    std::cout << "\nTotal Paket Dikirim: " << deliveredShipments.size() << std::endl;
    
    // Breakdown by service type
    int standardCount = 0, expressCount = 0, intlCount = 0;
    double standardRevenue = 0, expressRevenue = 0, intlRevenue = 0;
    
    for (const auto& shipment : deliveredShipments) {
        if (shipment.getShippingType() == "Standard") {
            standardCount++;
            standardRevenue += shipment.getTotalCost();
        } else if (shipment.getShippingType() == "Express") {
            expressCount++;
            expressRevenue += shipment.getTotalCost();
        } else if (shipment.getShippingType() == "International") {
            intlCount++;
            intlRevenue += shipment.getTotalCost();
        }
    }
    
    std::cout << "\n--- BREAKDOWN LAYANAN ---" << std::endl;
    std::cout << "Standard: " << standardCount << " paket | Rp " << standardRevenue << std::endl;
    std::cout << "Express: " << expressCount << " paket | Rp " << expressRevenue << std::endl;
    std::cout << "International: " << intlCount << " paket | Rp " << intlRevenue << std::endl;
    
    std::cout << "\n--- TOTAL PENDAPATAN ---" << std::endl;
    std::cout << "Pendapatan Total: Rp " << totalRevenue << std::endl;
    
    // Simpan ke file binary
    if (FileManager::saveShipmentManifest(deliveredShipments)) {
        std::cout << "\n✓ Laporan telah disimpan ke manifest.txt" << std::endl;
    }
}

double EcoTransSystem::calculateTotalRevenue() {
    double total = 0;
    for (const auto& shipment : deliveredShipments) {
        total += shipment.getTotalCost();
    }
    return total;
}

// ===== HELPER METHODS =====
void EcoTransSystem::registerCustomer() {
    std::cout << "\n========== REGISTRASI PELANGGAN BARU ==========" << std::endl;
    
    std::string id, name, phone, address, city;
    
    std::cout << "ID Pelanggan: ";
    std::cin.ignore();
    std::getline(std::cin, id);
    
    std::cout << "Nama Lengkap: ";
    std::getline(std::cin, name);
    
    std::cout << "Nomor Telepon: ";
    std::getline(std::cin, phone);
    
    std::cout << "Alamat: ";
    std::getline(std::cin, address);
    
    std::cout << "Kota: ";
    std::getline(std::cin, city);
    
    Customer customer(id, name, phone, address, city);
    registeredCustomers.push_back(customer);
    
    // Simpan ke file biner
    FileManager::saveCustomerBinary(registeredCustomers);
    
    std::cout << "\n✓ Pelanggan berhasil didaftarkan!" << std::endl;
}

void EcoTransSystem::viewShipmentQueue() {
    std::cout << "\n========== ANTREAN PAKET AKTIF ==========" << std::endl;
    
    if (shipmentQueue.empty()) {
        std::cout << "Tidak ada paket di antrean." << std::endl;
        return;
    }
    
    // STL Queue tidak bisa diakses dengan index, jadi kita perlu membuat temporary queue
    std::queue<Shipment> tempQueue = shipmentQueue;
    int counter = 1;
    
    while (!tempQueue.empty()) {
        Shipment& shipment = tempQueue.front();
        std::cout << "\n" << counter << ". Resi: " << shipment.getReceiptNumber()
                  << " | " << shipment.getName() << " | Berat: " << shipment.getWeight() << " kg"
                  << " | Biaya: Rp " << shipment.getTotalCost() << std::endl;
        tempQueue.pop();
        counter++;
    }
}

void EcoTransSystem::viewDeliveredShipments() {
    std::cout << "\n========== RIWAYAT PENGIRIMAN ==========" << std::endl;
    
    if (deliveredShipments.empty()) {
        std::cout << "Belum ada riwayat pengiriman." << std::endl;
        return;
    }
    
    for (size_t i = 0; i < deliveredShipments.size(); i++) {
        std::cout << "\n" << (i + 1) << ". " << deliveredShipments[i].getReceiptNumber()
                  << " | Status: " << deliveredShipments[i].getStatusString()
                  << " | Biaya: Rp " << deliveredShipments[i].getTotalCost() << std::endl;
    }
}

void EcoTransSystem::updateShipmentStatus() {
    std::string resiNumber;
    std::cout << "\n========== UPDATE STATUS PAKET ==========" << std::endl;
    std::cout << "Masukkan nomor resi: ";
    std::cin.ignore();
    std::getline(std::cin, resiNumber);
    
    if (trackingMap.find(resiNumber) != trackingMap.end()) {
        std::cout << "\nStatus saat ini: " << trackingMap[resiNumber].getStatusString() << std::endl;
        std::cout << "Pilih status baru:\n1. PENDING\n2. ON PROCESS\n3. DELIVERED\nPilihan: ";
        
        int choice;
        std::cin >> choice;
        
        if (choice == 1) {
            trackingMap[resiNumber].updateStatus(PENDING);
        } else if (choice == 2) {
            trackingMap[resiNumber].updateStatus(ON_PROCESS);
        } else if (choice == 3) {
            trackingMap[resiNumber].updateStatus(DELIVERED);
        }
        
        std::cout << "\n✓ Status berhasil diperbarui!" << std::endl;
    } else {
        std::cout << "\n✗ Paket tidak ditemukan!" << std::endl;
    }
}

Shipment EcoTransSystem::createShipmentFromInput() {
    std::string senderId, senderName, senderPhone, senderAddr, senderCity;
    std::string destName, destPhone, destAddr, destCity;
    double weight, distance;
    std::string origin, destination, serviceType;
    int serviceChoice;
    
    std::cin.ignore();
    
    std::cout << "\n--- DATA PENGIRIM ---" << std::endl;
    std::cout << "ID Pengirim: ";
    std::getline(std::cin, senderId);
    
    std::cout << "Nama Pengirim: ";
    std::getline(std::cin, senderName);
    
    std::cout << "Telepon Pengirim: ";
    std::getline(std::cin, senderPhone);
    
    std::cout << "Alamat Pengirim: ";
    std::getline(std::cin, senderAddr);
    
    std::cout << "Kota Pengirim: ";
    std::getline(std::cin, senderCity);
    
    std::cout << "\n--- DATA PENERIMA ---" << std::endl;
    std::cout << "Nama Penerima: ";
    std::getline(std::cin, destName);
    
    std::cout << "Telepon Penerima: ";
    std::getline(std::cin, destPhone);
    
    std::cout << "Alamat Penerima: ";
    std::getline(std::cin, destAddr);
    
    std::cout << "Kota Penerima: ";
    std::getline(std::cin, destCity);
    
    std::cout << "\n--- DATA PENGIRIMAN ---" << std::endl;
    std::cout << "Asal (Kota): ";
    std::getline(std::cin, origin);
    
    std::cout << "Tujuan (Kota): ";
    std::getline(std::cin, destination);
    
    std::cout << "Berat Paket (kg): ";
    std::cin >> weight;
    
    std::cout << "Jarak Pengiriman (km): ";
    std::cin >> distance;
    
    std::cout << "\nPilih Jenis Layanan:\n1. Standard (3-5 hari)\n2. Express (1-2 hari)\n3. International (7-14 hari)\nPilihan: ";
    std::cin >> serviceChoice;
    
    if (serviceChoice == 1) {
        serviceType = "Standard";
    } else if (serviceChoice == 2) {
        serviceType = "Express";
    } else if (serviceChoice == 3) {
        serviceType = "International";
    } else {
        serviceType = "Standard";
    }
    
    // Create Shipment with receiver info (for destination)
    Shipment shipment(senderId, senderName, senderPhone, senderAddr, senderCity,
                     destName, destPhone, destAddr, destCity, weight, origin, destination, serviceType, distance);
    
    return shipment;
}

void EcoTransSystem::displayMenu() {
    std::cout << "\n";
    std::cout << "======================================\n";
    std::cout << "   ECOTRANS - LOGISTICS SYSTEM\n";
    std::cout << "   Simulasi Pengiriman Barang\n";
    std::cout << "======================================\n";
    std::cout << "\n1.  Daftar Pelanggan Baru\n";
    std::cout << "2.  Input Pengiriman Baru\n";
    std::cout << "3.  Tracking Paket\n";
    std::cout << "4.  Lihat Antrean Paket\n";
    std::cout << "5.  Proses Pengiriman (Queue Processing)\n";
    std::cout << "6.  Lihat Riwayat Pengiriman\n";
    std::cout << "7.  Update Status Paket\n";
    std::cout << "8.  Laporan Pendapatan\n";
    std::cout << "9.  Lihat Data Pelanggan\n";
    std::cout << "10. Keluar\n";
    std::cout << "\nPilihan: ";
}

int EcoTransSystem::getMenuChoice() {
    int choice;
    std::cin >> choice;
    return choice;
}
