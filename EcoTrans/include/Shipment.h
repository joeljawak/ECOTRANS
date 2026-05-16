#ifndef SHIPMENT_H
#define SHIPMENT_H

#include <string>
#include <iostream>
#include <sstream>
#include <ctime>
#include <random>
#include "Customer.h"
#include "DeliveryService.h"

// Enum untuk status paket
enum ShipmentStatus {
    PENDING,
    ON_PROCESS,
    DELIVERED
};

// Class untuk data Paket Pengiriman dengan MULTIPLE INHERITANCE
class Shipment : public Customer, public DeliveryService {
private:
    std::string receiptNumber;      // Nomor resi (ENKAPSULASI)
    double weight;                   // Berat paket (ENKAPSULASI) - harus > 0
    std::string origin;              // Asal (ENKAPSULASI)
    std::string destination;         // Tujuan (ENKAPSULASI)
    ShipmentStatus status;          // Status paket (ENKAPSULASI)
    double totalCost;               // Ongkos kirim total (ENKAPSULASI)
    std::string shippingType;       // Jenis layanan
    double distance;                // Jarak pengiriman
    std::string sendDate;           // Tanggal pengiriman
    
    // Private helper untuk generate nomor resi
    std::string generateReceiptNumber();
    
public:
    // Constructor
    Shipment();
    Shipment(const std::string& customerId, const std::string& senderName,
             const std::string& senderPhone, const std::string& senderAddr,
             const std::string& senderCity, const std::string& receiverName,
             const std::string& receiverPhone, const std::string& receiverAddr,
             const std::string& receiverCity, double w, const std::string& org,
             const std::string& dest, const std::string& service, double dist);
    
    // Destructor
    virtual ~Shipment() {}
    
    // Getter dengan ENKAPSULASI
    std::string getReceiptNumber() const { return receiptNumber; }
    double getWeight() const { return weight; }
    std::string getOrigin() const { return origin; }
    std::string getDestination() const { return destination; }
    ShipmentStatus getStatus() const { return status; }
    double getTotalCost() const { return totalCost; }
    std::string getShippingType() const { return shippingType; }
    double getDistance() const { return distance; }
    std::string getSendDate() const { return sendDate; }
    
    // Setter dengan validasi - ENKAPSULASI
    bool setWeight(double w) {
        if (w > 0) {
            weight = w;
            return true;
        }
        std::cerr << "Error: Berat harus lebih besar dari 0!" << std::endl;
        return false;
    }
    
    void setStatus(ShipmentStatus s) { status = s; }
    void setOrigin(const std::string& org) { origin = org; }
    void setDestination(const std::string& dest) { destination = dest; }
    void setShippingType(const std::string& type) { shippingType = type; }
    
    // Method untuk generate nomor resi otomatis (AUTO-RECEIPT)
    void generateNewReceipt();
    
    // POLYMORPHISM - Implementasi calculateCost dari DeliveryService
    double calculateCost(double w, double dist = 0) override;
    
    // POLYMORPHISM - Implementasi getEstimate dari DeliveryService
    std::string getEstimate() const override;
    
    // Method untuk update status paket (TRACKING SYSTEM)
    void updateStatus(ShipmentStatus newStatus);
    std::string getStatusString() const;
    
    // Method untuk menampilkan informasi paket
    void displayShipmentInfo() const;
    void displayDetailedInfo() const;
};

#endif // SHIPMENT_H
