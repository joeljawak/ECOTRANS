#ifndef DELIVERY_SERVICE_H
#define DELIVERY_SERVICE_H

#include <string>
#include <iostream>

// Abstract Base Class untuk semua jenis layanan pengiriman
class DeliveryService {
protected:
    double baseCost;
    std::string serviceName;

public:
    DeliveryService(double cost, const std::string& name) 
        : baseCost(cost), serviceName(name) {}
    
    // Virtual Destructor untuk memastikan penghapusan objek yang bersih
    virtual ~DeliveryService() {}
    
    // Pure Virtual Function untuk hitung biaya
    virtual double calculateCost(double weight, double distance = 0) = 0;
    
    // Pure Virtual Function untuk estimasi waktu
    virtual std::string getEstimate() const = 0;
    
    // Virtual Function untuk mendapat nama layanan
    virtual std::string getServiceName() const {
        return serviceName;
    }
    
    virtual double getBaseCost() const {
        return baseCost;
    }
};

#endif // DELIVERY_SERVICE_H
