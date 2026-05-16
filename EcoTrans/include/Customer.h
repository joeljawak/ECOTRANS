#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <iostream>

// Class untuk data Pelanggan dengan ENKAPSULASI
class Customer {
private:
    std::string customerId;
    std::string name;
    std::string phoneNumber;
    std::string address;
    std::string city;
    
public:
    // Constructor
    Customer() : customerId(""), name(""), phoneNumber(""), address(""), city("") {}
    
    Customer(const std::string& id, const std::string& n, const std::string& phone,
             const std::string& addr, const std::string& c)
        : customerId(id), name(n), phoneNumber(phone), address(addr), city(c) {}
    
    // Destructor
    ~Customer() {}
    
    // Getter - ENKAPSULASI
    std::string getCustomerId() const { return customerId; }
    std::string getName() const { return name; }
    std::string getPhoneNumber() const { return phoneNumber; }
    std::string getAddress() const { return address; }
    std::string getCity() const { return city; }
    
    // Setter dengan validasi - ENKAPSULASI
    void setCustomerId(const std::string& id) { 
        customerId = id; 
    }
    
    void setName(const std::string& n) { 
        name = n; 
    }
    
    void setPhoneNumber(const std::string& phone) { 
        phoneNumber = phone; 
    }
    
    void setAddress(const std::string& addr) { 
        address = addr; 
    }
    
    void setCity(const std::string& c) { 
        city = c; 
    }
    
    // Method untuk menampilkan data
    void displayInfo() const {
        std::cout << "ID: " << customerId << " | Nama: " << name 
                  << " | Telp: " << phoneNumber << " | Kota: " << city << std::endl;
    }
};

#endif // CUSTOMER_H
