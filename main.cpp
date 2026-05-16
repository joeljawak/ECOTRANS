#include "include/System.h"
#include <iostream>

int main() {    
    std::cout << "Initializing EcoTrans System..." << std::endl;
    
    EcoTransSystem system;
    int choice = 0;
    
    while (true) {
        system.displayMenu();
        choice = system.getMenuChoice();
        
        switch(choice) {
            case 1:
                system.registerCustomer();
                break;
                
            case 2:

                system.addNewShipment();
                break;
                
            case 3:
                system.trackShipment();
                break;
                
            case 4:
                system.viewShipmentQueue();
                break;
                
            case 5:
                system.processQueue();
                break;
                
            case 6:
                system.viewDeliveredShipments();
                break;
                
            case 7:
                system.updateShipmentStatus();
                break;
                
            case 8:
                system.generateShippingReport();
                break;
                
            case 9:
                FileManager::displayCustomers();
                break;
                
            case 10:
                std::cout << "\nTerima kasih telah menggunakan EcoTrans System!" << std::endl;
                std::cout << "Program ditutup..." << std::endl;
                return 0;
                
            default:
                std::cout << "\n✗ Pilihan tidak valid. Silakan coba lagi." << std::endl;
        }
    }
    
    return 0;
}
