#include "../include/Shipment.h"
#include "../include/ShippingService.h"

// Constructor default
Shipment::Shipment() 
    : Customer(), DeliveryService(0, "Standard"), weight(0), origin(""), 
      destination(""), status(PENDING), totalCost(0), shippingType("Standard"), 
      distance(0) {
    receiptNumber = generateReceiptNumber();
}

// Constructor dengan parameter
Shipment::Shipment(const std::string& customerId, const std::string& senderName,
                   const std::string& senderPhone, const std::string& senderAddr,
                   const std::string& senderCity, const std::string& receiverName,
                   const std::string& receiverPhone, const std::string& receiverAddr,
                   const std::string& receiverCity, double w, const std::string& org,
                   const std::string& dest, const std::string& service, double dist)
    : Customer(customerId, senderName, senderPhone, senderAddr, senderCity),
      DeliveryService(10000, service), weight(w), origin(org), destination(dest),
      status(PENDING), shippingType(service), distance(dist) {
    receiptNumber = generateReceiptNumber();
    totalCost = calculateCost(weight, distance);
}

// Generate nomor resi unik secara otomatis
std::string Shipment::generateReceiptNumber() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(100000, 999999);
    
    time_t now = time(0);
    tm* timeinfo = localtime(&now);
    
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y%m%d", timeinfo);
    
    std::string receipt = std::string(buffer) + "-" + std::to_string(dis(gen));
    return receipt;
}

// Generate nomor resi baru
void Shipment::generateNewReceipt() {
    receiptNumber = generateReceiptNumber();
}

// POLYMORPHISM - Hitung biaya berdasarkan jenis layanan
double Shipment::calculateCost(double w, double dist) {
    if (shippingType == "Standard") {
        StandardShipping std;
        totalCost = std.calculateCost(w, dist);
    } else if (shippingType == "Express") {
        ExpressShipping exp;
        totalCost = exp.calculateCost(w, dist);
    } else if (shippingType == "International") {
        InternationalShipping intl;
        totalCost = intl.calculateCost(w, dist);
    }
    return totalCost;
}

// POLYMORPHISM - Estimasi waktu pengiriman
std::string Shipment::getEstimate() const {
    if (shippingType == "Standard") {
        StandardShipping std;
        return std.getEstimate();
    } else if (shippingType == "Express") {
        ExpressShipping exp;
        return exp.getEstimate();
    } else if (shippingType == "International") {
        InternationalShipping intl;
        return intl.getEstimate();
    }
    return "Tidak diketahui";
}

// Update status paket
void Shipment::updateStatus(ShipmentStatus newStatus) {
    status = newStatus;
}

// Get status dalam bentuk string - const version
std::string Shipment::getStatusString() const {
    switch(status) {
        case PENDING: return "PENDING";
        case ON_PROCESS: return "ON PROCESS";
        case DELIVERED: return "DELIVERED";
        default: return "UNKNOWN";
    }
}

// Menampilkan informasi paket
void Shipment::displayShipmentInfo() const {
    std::cout << "\n========== INFORMASI PAKET ==========" << std::endl;
    std::cout << "Nomor Resi: " << receiptNumber << std::endl;
    std::cout << "Pengirim: " << getName() << std::endl;
    std::cout << "Asal: " << origin << " | Tujuan: " << destination << std::endl;
    std::cout << "Berat: " << weight << " kg | Jenis Layanan: " << shippingType << std::endl;
    std::cout << "Status: " << getStatusString() << std::endl;
    std::cout << "Biaya: Rp " << totalCost << std::endl;
    std::cout << "Estimasi: " << getEstimate() << std::endl;
    std::cout << "====================================\n" << std::endl;
}

// Menampilkan informasi detail paket
void Shipment::displayDetailedInfo() const {
    std::cout << "\n========= DETAIL PAKET LENGKAP =======" << std::endl;
    std::cout << "Nomor Resi: " << receiptNumber << std::endl;
    std::cout << "\n--- DATA PENGIRIM ---" << std::endl;
    std::cout << "Nama: " << getName() << std::endl;
    std::cout << "Telepon: " << getPhoneNumber() << std::endl;
    std::cout << "Alamat: " << getAddress() << ", " << getCity() << std::endl;
    std::cout << "\n--- DATA PENGIRIMAN ---" << std::endl;
    std::cout << "Asal: " << origin << std::endl;
    std::cout << "Tujuan: " << destination << std::endl;
    std::cout << "Berat: " << weight << " kg" << std::endl;
    std::cout << "Jenis Layanan: " << shippingType << std::endl;
    std::cout << "Jarak: " << distance << " km" << std::endl;
    std::cout << "\n--- STATUS & BIAYA ---" << std::endl;
    std::cout << "Status: " << getStatusString() << std::endl;
    std::cout << "Biaya: Rp " << totalCost << std::endl;
    std::cout << "Estimasi Pengiriman: " << getEstimate() << std::endl;
    std::cout << "Tanggal Pengiriman: " << sendDate << std::endl;
    std::cout << "====================================\n" << std::endl;
}
