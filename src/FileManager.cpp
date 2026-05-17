#include "../include/FileManager.h"
#include <iostream>
#include <direct.h>
#include <iomanip>
#include <sstream>
#include <sys/stat.h>

const std::string FileManager::MANIFEST_FILE = "data/manifest.txt";
const std::string FileManager::CUSTOMER_FILE  = "data/customers.dat";

static void ensureDataDir() {
    //_mkdir("data");
}

// Helper format Rupiah tanpa scientific notation
static std::string formatRupiah(double amount) {
    long long val = static_cast<long long>(amount);
    std::string s = std::to_string(val);
    int insertPos = static_cast<int>(s.length()) - 3;
    while (insertPos > 0) {
        s.insert(insertPos, ".");
        insertPos -= 3;
    }
    return "Rp " + s;
}

bool FileManager::saveShipmentManifest(const std::vector<Shipment>& shipments) {
    ensureDataDir();
    std::ofstream file(MANIFEST_FILE);
    if (!file.is_open()) {
        std::cerr << "Error: Tidak dapat membuka file manifest!" << std::endl;
        return false;
    }

    time_t now = time(0);
    char timeBuf[64];
    strftime(timeBuf, sizeof(timeBuf), "%d-%m-%Y %H:%M:%S", localtime(&now));

    file << "===============================================\n";
    file << "        MANIFEST PENGIRIMAN HARIAN\n";
    file << "        Dibuat: " << timeBuf << "\n";
    file << "===============================================\n\n";

    for (size_t i = 0; i < shipments.size(); i++) {
        const Shipment& s = shipments[i];
        file << "PAKET " << (i + 1) << ":\n";
        file << "  Nomor Resi  : " << s.getReceiptNumber() << "\n";
        file << "  Pengirim    : " << s.getName() << " (" << s.getPhoneNumber() << ")\n";
        file << "  Penerima    : " << s.getReceiverName() << " (" << s.getReceiverPhone() << ")\n";
        file << "  Asal        : " << s.getOrigin() << "\n";
        file << "  Tujuan      : " << s.getDestination() << "\n";
        file << "  Berat       : " << s.getWeight() << " kg\n";
        file << "  Layanan     : " << s.getShippingType() << "\n";
        file << "  Biaya       : " << formatRupiah(s.getTotalCost()) << "\n";
        file << "  Status      : " << s.getStatusString() << "\n";
        file << "  Estimasi    : " << s.getEstimate() << "\n";
        file << "  Tgl Masuk   : " << s.getSendDate() << "\n";
        file << "---\n\n";
    }

    double totalRevenue = 0;
    for (const auto& s : shipments) totalRevenue += s.getTotalCost();

    file << "===============================================\n";
    file << "Total Paket      : " << shipments.size() << "\n";
    file << "Total Pendapatan : " << formatRupiah(totalRevenue) << "\n";
    file << "===============================================\n";

    file.close();
    return true;
}

bool FileManager::appendShipmentManifest(const Shipment& shipment) {
    std::vector<Shipment> shipments = loadShipmentManifest();
    shipments.push_back(shipment);
    return saveShipmentManifest(shipments);
}

std::vector<Shipment> FileManager::loadShipmentManifest() {
    return std::vector<Shipment>();
}

bool FileManager::saveCustomerBinary(const std::vector<Customer>& customers) {
    ensureDataDir();
    std::ofstream file(CUSTOMER_FILE, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Tidak dapat membuka file pelanggan!" << std::endl;
        return false;
    }

    auto writeStr = [&](const std::string& s) {
        int len = static_cast<int>(s.size());
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(s.c_str(), len);
    };

    int count = static_cast<int>(customers.size());
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (const auto& c : customers) {
        writeStr(c.getCustomerId());
        writeStr(c.getName());
        writeStr(c.getPhoneNumber());
        writeStr(c.getAddress());
        writeStr(c.getCity());
    }
    file.close();
    return true;
}

bool FileManager::appendCustomerBinary(const Customer& customer) {
    std::vector<Customer> customers = loadCustomerBinary();
    customers.push_back(customer);
    return saveCustomerBinary(customers);
}

std::vector<Customer> FileManager::loadCustomerBinary() {
    std::vector<Customer> customers;
    std::ifstream file(CUSTOMER_FILE, std::ios::binary);
    if (!file.is_open()) return customers;

    auto readStr = [&]() -> std::string {
        int len = 0;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        if (len <= 0 || len > 10000) return "";
        std::string s(len, '\0');
        file.read(&s[0], len);
        return s;
    };

    int count = 0;
    file.read(reinterpret_cast<char*>(&count), sizeof(count));
    for (int i = 0; i < count && file.good(); i++) {
        std::string id      = readStr();
        std::string name    = readStr();
        std::string phone   = readStr();
        std::string address = readStr();
        std::string city    = readStr();
        customers.emplace_back(id, name, phone, address, city);
    }
    file.close();
    return customers;
}

bool FileManager::fileExists(const std::string& filename) {
    std::ifstream f(filename);
    return f.good();
}

void FileManager::clearManifestFile() {
    std::ofstream file(MANIFEST_FILE);
    file.close();
}

void FileManager::displayManifest() {
    std::ifstream file(MANIFEST_FILE);
    if (!file.is_open()) {
        std::cout << "  File manifest tidak ditemukan!" << std::endl;
        return;
    }
    std::string line;
    while (std::getline(file, line)) std::cout << line << "\n";
    file.close();
}

void FileManager::displayCustomers() {
    std::vector<Customer> customers = loadCustomerBinary();

    if (customers.empty()) {
        std::cout << "\n  Tidak ada data pelanggan terdaftar." << std::endl;
        return;
    }

    std::cout << "\n=================================================" << std::endl;
    std::cout << "               DATA PELANGGAN" << std::endl;
    std::cout << "=================================================" << std::endl;
    std::cout << std::left
              << std::setw(4)  << "No"
              << std::setw(10) << "ID"
              << std::setw(22) << "Nama"
              << std::setw(16) << "Telepon"
              << "Kota" << std::endl;
    std::cout << std::string(65, '-') << std::endl;

    for (size_t i = 0; i < customers.size(); i++) {
        std::cout << std::left
                  << std::setw(4)  << (i + 1)
                  << std::setw(10) << customers[i].getCustomerId()
                  << std::setw(22) << customers[i].getName()
                  << std::setw(16) << customers[i].getPhoneNumber()
                  << customers[i].getCity() << std::endl;
    }
    std::cout << "=================================================" << std::endl;
    std::cout << "Total: " << customers.size() << " pelanggan" << std::endl;
}
