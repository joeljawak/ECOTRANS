#ifndef SYSTEM_H
#define SYSTEM_H

#include <queue>
#include <vector>
#include <string>
#include <map>
#include "Shipment.h"
#include "Customer.h"
#include "FileManager.h"

// Class untuk sistem EcoTrans menggunakan STL Queue (Antrean Paket)
class EcoTransSystem {
private:
    std::queue<Shipment> shipmentQueue;           // STL QUEUE - Antrean paket
    std::vector<Shipment> deliveredShipments;     // Riwayat pengiriman
    std::vector<Customer> registeredCustomers;    // Data pelanggan
    std::map<std::string, Shipment> trackingMap;  // Untuk tracking system
    
public:
    EcoTransSystem();
    ~EcoTransSystem();
    
    // FITUR 1: Shipment Entry - Admin memasukkan data pengiriman
    void addNewShipment();
    
    // FITUR 2: Auto-Receipt - Generate nomor resi otomatis
    std::string generateAutoReceipt();
    
    // FITUR 3: Tracking System - User tracking paket dengan nomor resi
    void trackShipment();
    
    // FITUR 4: Queue Processing - Memberangkatkan paket dari antrean
    void processQueue();
    void shipNextPackage();
    
    // FITUR 5: Shipping Report - Laporan pendapatan periode
    void generateShippingReport();
    double calculateTotalRevenue();
    
    // Helper methods
    void displayMenu();
    void registerCustomer();
    void viewShipmentQueue();
    void viewDeliveredShipments();
    void updateShipmentStatus();
    
    // Internal helpers
    Shipment createShipmentFromInput();
    int getMenuChoice();
};

#endif // SYSTEM_H
