#ifndef SHIPMENT_H
#define SHIPMENT_H

#include <string>
#include <iostream>
#include <sstream>
#include <ctime>
#include <random>
#include <atomic>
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
    std::string    receiptNumber;   // Nomor resi (ENKAPSULASI)
    double         weight;          // Berat paket (ENKAPSULASI) - harus > 0
    std::string    origin;          // Asal (ENKAPSULASI)
    std::string    destination;     // Tujuan (ENKAPSULASI)
    ShipmentStatus status;          // Status paket (ENKAPSULASI)
    double         totalCost;       // Ongkos kirim total (ENKAPSULASI)
    std::string    shippingType;    // Jenis layanan
    double         distance;        // Jarak pengiriman
    std::string    sendDate;        // Tanggal pengiriman

    // Data penerima (terpisah, karena Customer base class untuk pengirim)
    std::string receiverName;
    std::string receiverPhone;
    std::string receiverAddress;
    std::string receiverCity;

    // Private helpers
    std::string generateReceiptNumber();
    std::string getCurrentDate();

public:
    // Constructors
    Shipment();
    Shipment(const std::string& customerId, const std::string& senderName,
             const std::string& senderPhone, const std::string& senderAddr,
             const std::string& senderCity,  const std::string& rcvName,
             const std::string& rcvPhone,    const std::string& rcvAddr,
             const std::string& rcvCity,     double w,
             const std::string& org,         const std::string& dest,
             const std::string& service,     double dist);

    virtual ~Shipment() {}

    // ===== GETTER - ENKAPSULASI =====
    std::string    getReceiptNumber()   const { return receiptNumber; }
    double         getWeight()          const { return weight; }
    std::string    getOrigin()          const { return origin; }
    std::string    getDestination()     const { return destination; }
    ShipmentStatus getStatus()          const { return status; }
    double         getTotalCost()       const { return totalCost; }
    std::string    getShippingType()    const { return shippingType; }
    double         getDistance()        const { return distance; }
    std::string    getSendDate()        const { return sendDate; }
    std::string    getReceiverName()    const { return receiverName; }
    std::string    getReceiverPhone()   const { return receiverPhone; }
    std::string    getReceiverAddress() const { return receiverAddress; }
    std::string    getReceiverCity()    const { return receiverCity; }

    // ===== SETTER dengan validasi - ENKAPSULASI =====
    bool setWeight(double w) {
        if (w > 0) { weight = w; return true; }
        std::cerr << "Error: Berat harus lebih besar dari 0!" << std::endl;
        return false;
    }
    void setStatus(ShipmentStatus s)              { status = s; }
    void setOrigin(const std::string& org)        { origin = org; }
    void setDestination(const std::string& dest)  { destination = dest; }
    void setShippingType(const std::string& type) { shippingType = type; }
    void setReceiverName(const std::string& n)    { receiverName = n; }
    void setReceiverPhone(const std::string& p)   { receiverPhone = p; }
    void setReceiverAddress(const std::string& a) { receiverAddress = a; }
    void setReceiverCity(const std::string& c)    { receiverCity = c; }

    // Generate ulang nomor resi
    void generateNewReceipt();

    // POLYMORPHISM - Implementasi pure virtual dari DeliveryService
    double      calculateCost(double w, double dist = 0) override;
    std::string getEstimate() const override;

    // Tracking & Status
    void        updateStatus(ShipmentStatus newStatus);
    std::string getStatusString() const;

    // Display
    void displayShipmentInfo()  const;
    void displayDetailedInfo()  const;
};

#endif // SHIPMENT_H
