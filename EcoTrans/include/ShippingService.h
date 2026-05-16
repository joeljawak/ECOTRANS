#ifndef SHIPPING_SERVICE_H
#define SHIPPING_SERVICE_H

#include "DeliveryService.h"

// Layanan pengiriman Standard - POLYMORPHISM
class StandardShipping : public DeliveryService {
public:
    StandardShipping() : DeliveryService(10000, "Standard") {}
    
    double calculateCost(double weight, double distance = 0) override {
        // Biaya = Biaya Dasar + (Berat * 5000)
        return baseCost + (weight * 5000);
    }
    
    std::string getEstimate() const override {
        return "3-5 hari kerja";
    }
};

// Layanan pengiriman Express - POLYMORPHISM
class ExpressShipping : public DeliveryService {
private:
    static const double ADMIN_FEE; // Biaya admin
    
public:
    ExpressShipping() : DeliveryService(50000, "Express") {}
    
    double calculateCost(double weight, double distance = 0) override {
        // Biaya = (Biaya Dasar x 2) + (Berat x 5000) + Biaya Admin
        return (baseCost * 2) + (weight * 5000) + ADMIN_FEE;
    }
    
    std::string getEstimate() const override {
        return "1-2 hari kerja";
    }
};

// Layanan pengiriman International - POLYMORPHISM
class InternationalShipping : public DeliveryService {
public:
    InternationalShipping() : DeliveryService(100000, "International") {}
    
    double calculateCost(double weight, double distance = 0) override {
        // Biaya = Biaya Dasar + (Berat x 10000) + (Jarak x 100)
        if (distance <= 0) distance = 1; // Default jika tidak ada jarak
        return baseCost + (weight * 10000) + (distance * 100);
    }
    
    std::string getEstimate() const override {
        return "7-14 hari kerja";
    }
};

#endif // SHIPPING_SERVICE_H
