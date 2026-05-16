#include "include/DeliveryService.h"
#include "include/ShippingService.h"
#include "include/Customer.h"
#include "include/Shipment.h"
#include "include/FileManager.h"
#include <iostream>

void testPolymorphism() {
    std::cout << "\n=== TEST POLYMORPHISM ===" << std::endl;
    
    // Test calculateCost berbeda per layanan
    StandardShipping std;
    ExpressShipping exp;
    InternationalShipping intl;
    
    double berat = 5;
    double jarak = 100;
    
    std::cout << "\nBerat: " << berat << " kg, Jarak: " << jarak << " km\n" << std::endl;
    
    std::cout << "Standard: Rp " << std.calculateCost(berat, jarak) << " | " << std.getEstimate() << std::endl;
    std::cout << "Express: Rp " << exp.calculateCost(berat, jarak) << " | " << exp.getEstimate() << std::endl;
    std::cout << "International: Rp " << intl.calculateCost(berat, jarak) << " | " << intl.getEstimate() << std::endl;
}

void testEncapsulation() {
    std::cout << "\n=== TEST ENCAPSULATION ===" << std::endl;
    
    Shipment paket;
    
    // Test validasi berat > 0
    std::cout << "\nTest 1: Set berat negatif (-5)" << std::endl;
    bool result = paket.setWeight(-5);
    std::cout << "Result: " << (result ? "BERHASIL" : "GAGAL - Berat harus > 0") << std::endl;
    
    std::cout << "\nTest 2: Set berat positif (5)" << std::endl;
    result = paket.setWeight(5);
    std::cout << "Result: " << (result ? "BERHASIL" : "GAGAL") << std::endl;
    std::cout << "Berat sekarang: " << paket.getWeight() << " kg" << std::endl;
}

void testMultipleInheritance() {
    std::cout << "\n=== TEST MULTIPLE INHERITANCE ===" << std::endl;
    
    Shipment paket("CUST001", "Budi Santoso", "081234567890", 
                   "Jl. Merdeka No. 10", "Jakarta",
                   "Rani Wijaya", "081987654321", 
                   "Jl. Sudirman No. 5", "Bandung",
                   3.5, "Jakarta", "Bandung", "Express", 120);
    
    std::cout << "\nData dari inheritance Customer:" << std::endl;
    std::cout << "Nama Pengirim: " << paket.getName() << std::endl;
    std::cout << "Telepon: " << paket.getPhoneNumber() << std::endl;
    
    std::cout << "\nData dari inheritance DeliveryService:" << std::endl;
    std::cout << "Layanan: " << paket.getShippingType() << std::endl;
    std::cout << "Biaya: Rp " << paket.getTotalCost() << std::endl;
    std::cout << "Estimasi: " << paket.getEstimate() << std::endl;
}

void testAutoReceipt() {
    std::cout << "\n=== TEST AUTO-RECEIPT ===" << std::endl;
    
    for (int i = 0; i < 3; i++) {
        Shipment paket;
        std::cout << "Resi " << (i+1) << ": " << paket.getReceiptNumber() << std::endl;
    }
}

void testFileIO() {
    std::cout << "\n=== TEST FILE I/O ===" << std::endl;
    
    // Test binary file
    std::vector<Customer> customers;
    customers.push_back(Customer("C001", "Ahmad Dahlan", "081234567890", "Jl. Merdeka 10", "Jakarta"));
    customers.push_back(Customer("C002", "Siti Nurhaliza", "081987654321", "Jl. Sudirman 5", "Bandung"));
    
    if (FileManager::saveCustomerBinary(customers)) {
        std::cout << "✓ Penyimpanan data pelanggan (BINARY) berhasil" << std::endl;
    }
    
    // Load and verify
    std::vector<Customer> loaded = FileManager::loadCustomerBinary();
    std::cout << "✓ Loaded " << loaded.size() << " pelanggan dari file biner" << std::endl;
}

int main() {
    std::cout << "\n============================================" << std::endl;
    std::cout << "|   EcoTrans - Unit Test Verification      |" << std::endl;
    std::cout << "|   Testing All OOP Concepts               |" << std::endl;
    std::cout << "============================================\n" << std::endl;
    
    testPolymorphism();
    testEncapsulation();
    testMultipleInheritance();
    testAutoReceipt();
    testFileIO();
    
    std::cout << "\n==========================================" << std::endl;
    std::cout << "|   ✓ SEMUA TEST BERHASIL DIJALANKAN     |" << std::endl;
    std::cout << "==========================================\n" << std::endl;
    
    return 0;
}
