#include "../include/FileManager.h"
#include <iostream>
#include <sstream>
#include <cstring>

const std::string FileManager::MANIFEST_FILE = "data/manifest.txt";
const std::string FileManager::CUSTOMER_FILE = "data/customers.dat";

// FILE I/O TXT - Simpan manifest pengiriman
bool FileManager::saveShipmentManifest(const std::vector<Shipment>& shipments) {
    std::ofstream file(MANIFEST_FILE);
    if (!file.is_open()) {
        std::cerr << "Error: Tidak dapat membuka file manifest!" << std::endl;
        return false;
    }
    
    file << "===============================================\n";
    file << "        MANIFEST PENGIRIMAN HARIAN\n";
    file << "===============================================\n\n";
    
    for (size_t i = 0; i < shipments.size(); i++) {
        file << "PAKET " << (i + 1) << ":\n";
        file << "Nomor Resi: " << shipments[i].getReceiptNumber() << "\n";
        file << "Pengirim: " << shipments[i].getName() << " (" << shipments[i].getPhoneNumber() << ")\n";
        file << "Asal: " << shipments[i].getOrigin() << " | Tujuan: " << shipments[i].getDestination() << "\n";
        file << "Berat: " << shipments[i].getWeight() << " kg\n";
        file << "Layanan: " << shipments[i].getShippingType() << "\n";
        file << "Biaya: Rp " << shipments[i].getTotalCost() << "\n";
        file << "Status: " << shipments[i].getStatusString() << "\n";
        file << "Estimasi: " << shipments[i].getEstimate() << "\n";
        file << "---\n\n";
    }
    
    file << "===============================================\n";
    file << "Total Paket: " << shipments.size() << "\n";
    double totalRevenue = 0;
    for (const auto& ship : shipments) {
        totalRevenue += ship.getTotalCost();
    }
    file << "Total Pendapatan: Rp " << totalRevenue << "\n";
    file << "===============================================\n";
    
    file.close();
    return true;
}

// FILE I/O TXT - Tambah paket ke manifest
bool FileManager::appendShipmentManifest(const Shipment& shipment) {
    std::vector<Shipment> shipments = loadShipmentManifest();
    shipments.push_back(shipment);
    return saveShipmentManifest(shipments);
}

// FILE I/O TXT - Baca manifest pengiriman
std::vector<Shipment> FileManager::loadShipmentManifest() {
    std::vector<Shipment> shipments;
    // Untuk simplifikasi, kita tidak reload dari text file
    // Implementasi penuh akan memerlukan parsing
    return shipments;
}

// FILE I/O BINARY - Simpan data pelanggan ke file biner (ENKAPSULASI data)
bool FileManager::saveCustomerBinary(const std::vector<Customer>& customers) {
    std::ofstream file(CUSTOMER_FILE, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Tidak dapat membuka file pelanggan!" << std::endl;
        return false;
    }
    
    // Simpan jumlah pelanggan
    int count = customers.size();
    file.write(reinterpret_cast<char*>(&count), sizeof(count));
    
    for (const auto& customer : customers) {
        // Simpan panjang string dan isinya
        std::string id = customer.getCustomerId();
        int len = id.length();
        file.write(reinterpret_cast<char*>(&len), sizeof(len));
        file.write(id.c_str(), len);
        
        std::string name = customer.getName();
        len = name.length();
        file.write(reinterpret_cast<char*>(&len), sizeof(len));
        file.write(name.c_str(), len);
        
        std::string phone = customer.getPhoneNumber();
        len = phone.length();
        file.write(reinterpret_cast<char*>(&len), sizeof(len));
        file.write(phone.c_str(), len);
        
        std::string address = customer.getAddress();
        len = address.length();
        file.write(reinterpret_cast<char*>(&len), sizeof(len));
        file.write(address.c_str(), len);
        
        std::string city = customer.getCity();
        len = city.length();
        file.write(reinterpret_cast<char*>(&len), sizeof(len));
        file.write(city.c_str(), len);
    }
    
    file.close();
    return true;
}

// FILE I/O BINARY - Tambah data pelanggan ke file biner
bool FileManager::appendCustomerBinary(const Customer& customer) {
    std::vector<Customer> customers = loadCustomerBinary();
    customers.push_back(customer);
    return saveCustomerBinary(customers);
}

// FILE I/O BINARY - Baca data pelanggan dari file biner
std::vector<Customer> FileManager::loadCustomerBinary() {
    std::vector<Customer> customers;
    std::ifstream file(CUSTOMER_FILE, std::ios::binary);
    
    if (!file.is_open()) {
        return customers; // Return empty vector jika file tidak ada
    }
    
    int count;
    file.read(reinterpret_cast<char*>(&count), sizeof(count));
    
    for (int i = 0; i < count; i++) {
        // Baca ID
        int len;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string id(len, ' ');
        file.read(&id[0], len);
        
        // Baca Name
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string name(len, ' ');
        file.read(&name[0], len);
        
        // Baca Phone
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string phone(len, ' ');
        file.read(&phone[0], len);
        
        // Baca Address
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string address(len, ' ');
        file.read(&address[0], len);
        
        // Baca City
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string city(len, ' ');
        file.read(&city[0], len);
        
        customers.push_back(Customer(id, name, phone, address, city));
    }
    
    file.close();
    return customers;
}

// Helper - Cek apakah file ada
bool FileManager::fileExists(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();
}

// Helper - Bersihkan manifest file
void FileManager::clearManifestFile() {
    std::ofstream file(MANIFEST_FILE);
    file.close();
}

// Tampilkan manifest
void FileManager::displayManifest() {
    std::ifstream file(MANIFEST_FILE);
    if (!file.is_open()) {
        std::cout << "File manifest tidak ditemukan!" << std::endl;
        return;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        std::cout << line << std::endl;
    }
    file.close();
}

// Tampilkan data pelanggan dari binary file
void FileManager::displayCustomers() {
    std::vector<Customer> customers = loadCustomerBinary();
    
    if (customers.empty()) {
        std::cout << "Tidak ada data pelanggan!" << std::endl;
        return;
    }
    
    std::cout << "\n======== DATA PELANGGAN ========" << std::endl;
    for (const auto& customer : customers) {
        customer.displayInfo();
    }
    std::cout << "================================\n" << std::endl;
}
