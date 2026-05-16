#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <fstream>
#include <vector>
#include <string>
#include "Shipment.h"
#include "Customer.h"

class FileManager {
private:
    static const std::string MANIFEST_FILE;
    static const std::string CUSTOMER_FILE;
    
public:
    // FILE I/O TXT - Manifest pengiriman harian
    static bool saveShipmentManifest(const std::vector<Shipment>& shipments);
    static bool appendShipmentManifest(const Shipment& shipment);
    static std::vector<Shipment> loadShipmentManifest();
    
    // FILE I/O BINARY - Data pelanggan
    static bool saveCustomerBinary(const std::vector<Customer>& customers);
    static bool appendCustomerBinary(const Customer& customer);
    static std::vector<Customer> loadCustomerBinary();
    
    // Helper functions
    static bool fileExists(const std::string& filename);
    static void clearManifestFile();
    
    // Fungsi untuk menampilkan laporan
    static void displayManifest();
    static void displayCustomers();
};

#endif // FILE_MANAGER_H
