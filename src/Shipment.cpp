#include "../include/Shipment.h"
#include "../include/ShippingService.h"
#include <iomanip>

static std::atomic<int> g_receiptCounter(1);

// Helper: format Rupiah tanpa scientific notation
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

std::string Shipment::getCurrentDate() {
    time_t now = time(0);
    tm* t = localtime(&now);
    char buf[12];
    strftime(buf, sizeof(buf), "%d-%m-%Y", t);
    return std::string(buf);
}

std::string Shipment::generateReceiptNumber() {
    time_t now = time(0);
    tm* t = localtime(&now);
    char dateBuf[10];
    strftime(dateBuf, sizeof(dateBuf), "%Y%m%d", t);

    int counter = g_receiptCounter.fetch_add(1);
    std::mt19937 gen(static_cast<unsigned>(now) ^ (static_cast<unsigned>(counter) << 16));
    std::uniform_int_distribution<int> dis(100, 999);

    std::ostringstream oss;
    oss << "ECO-" << dateBuf
        << "-" << dis(gen) << dis(gen)
        << "-" << std::setfill('0') << std::setw(3) << counter;
    return oss.str();
}

// ===== CONSTRUCTOR DEFAULT =====
Shipment::Shipment()
    : Customer(), DeliveryService(0, "Standard"),
      weight(0), origin(""), destination(""),
      status(PENDING), totalCost(0),
      shippingType("Standard"), distance(0),
      receiverName(""), receiverPhone(""), receiverAddress(""), receiverCity("")
{
    receiptNumber = generateReceiptNumber();
    sendDate      = getCurrentDate();
}

// ===== CONSTRUCTOR DENGAN PARAMETER =====
Shipment::Shipment(const std::string& customerId, const std::string& senderName,
                   const std::string& senderPhone, const std::string& senderAddr,
                   const std::string& senderCity,  const std::string& rcvName,
                   const std::string& rcvPhone,    const std::string& rcvAddr,
                   const std::string& rcvCity,     double w,
                   const std::string& org,         const std::string& dest,
                   const std::string& service,     double dist)
    : Customer(customerId, senderName, senderPhone, senderAddr, senderCity),
      DeliveryService(10000, service),
      weight(w), origin(org), destination(dest),
      status(PENDING), totalCost(0),
      shippingType(service), distance(dist),
      receiverName(rcvName), receiverPhone(rcvPhone),
      receiverAddress(rcvAddr), receiverCity(rcvCity)
{
    receiptNumber = generateReceiptNumber();
    sendDate      = getCurrentDate();
    totalCost     = calculateCost(weight, distance);
}

void Shipment::generateNewReceipt() {
    receiptNumber = generateReceiptNumber();
}

// ===== POLYMORPHISM - Hitung biaya =====
double Shipment::calculateCost(double w, double dist) {
    if (shippingType == "Standard") {
        StandardShipping svc;
        totalCost = svc.calculateCost(w, dist);
    } else if (shippingType == "Express") {
        ExpressShipping svc;
        totalCost = svc.calculateCost(w, dist);
    } else if (shippingType == "International") {
        InternationalShipping svc;
        totalCost = svc.calculateCost(w, dist);
    } else {
        StandardShipping svc;
        totalCost = svc.calculateCost(w, dist);
    }
    return totalCost;
}

// ===== POLYMORPHISM - Estimasi waktu =====
std::string Shipment::getEstimate() const {
    if (shippingType == "Standard") {
        StandardShipping svc; return svc.getEstimate();
    } else if (shippingType == "Express") {
        ExpressShipping svc;  return svc.getEstimate();
    } else if (shippingType == "International") {
        InternationalShipping svc; return svc.getEstimate();
    }
    return "Tidak diketahui";
}

void Shipment::updateStatus(ShipmentStatus newStatus) {
    status = newStatus;
}

std::string Shipment::getStatusString() const {
    switch (status) {
        case PENDING:    return "PENDING";
        case ON_PROCESS: return "ON PROCESS";
        case DELIVERED:  return "DELIVERED";
        default:         return "UNKNOWN";
    }
}

void Shipment::displayShipmentInfo() const {
    std::cout << "\n========== INFORMASI PAKET ==========" << std::endl;
    std::cout << "Nomor Resi    : " << receiptNumber    << std::endl;
    std::cout << "Pengirim      : " << getName()        << std::endl;
    std::cout << "Penerima      : " << receiverName     << std::endl;
    std::cout << "Asal          : " << origin           << std::endl;
    std::cout << "Tujuan        : " << destination      << std::endl;
    std::cout << "Berat         : " << weight << " kg"  << std::endl;
    std::cout << "Jenis Layanan : " << shippingType     << std::endl;
    std::cout << "Status        : " << getStatusString()<< std::endl;
    std::cout << "Biaya         : " << formatRupiah(totalCost) << std::endl;
    std::cout << "Estimasi      : " << getEstimate()    << std::endl;
    std::cout << "======================================" << std::endl;
}

void Shipment::displayDetailedInfo() const {
    std::cout << "\n========= DETAIL PAKET LENGKAP =======" << std::endl;
    std::cout << "Nomor Resi    : " << receiptNumber << std::endl;
    std::cout << "Tgl Masuk     : " << sendDate     << std::endl;

    std::cout << "\n--- DATA PENGIRIM ---" << std::endl;
    std::cout << "Nama          : " << getName()       << std::endl;
    std::cout << "Telepon       : " << getPhoneNumber()<< std::endl;
    std::cout << "Alamat        : " << getAddress() << ", " << getCity() << std::endl;

    std::cout << "\n--- DATA PENERIMA ---" << std::endl;
    std::cout << "Nama          : " << receiverName    << std::endl;
    std::cout << "Telepon       : " << receiverPhone   << std::endl;
    std::cout << "Alamat        : " << receiverAddress << ", " << receiverCity << std::endl;

    std::cout << "\n--- DETAIL PENGIRIMAN ---" << std::endl;
    std::cout << "Asal          : " << origin       << std::endl;
    std::cout << "Tujuan        : " << destination  << std::endl;
    std::cout << "Berat         : " << weight << " kg" << std::endl;
    std::cout << "Jarak         : " << distance << " km" << std::endl;
    std::cout << "Jenis Layanan : " << shippingType << std::endl;
    std::cout << "Estimasi      : " << getEstimate() << std::endl;

    std::cout << "\n--- STATUS & BIAYA ---" << std::endl;
    std::cout << "Status        : " << getStatusString()     << std::endl;
    std::cout << "Biaya         : " << formatRupiah(totalCost) << std::endl;
    std::cout << "======================================" << std::endl;
}
