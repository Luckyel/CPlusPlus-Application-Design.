#include <iostream>
#include <string>
#include "Job.h"
#include "JobManager.h"

int getPositiveNumber() {
    
    

    int value;

    while (true) {
        std::cout << "Enter a positive number: ";
        if (std::cin >> value && value > 0) {
            return value;
        }
        std::cout << "Invalid input. Try again.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}
double getPositiveDouble() {
    double value;

    while (true) {
        std::cout << "Enter a positive number: ";
        if (std::cin >> value && value > 0) {
            return value;
        }
        std::cout << "Invalid input. Try again.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

std::string getNonEmptyName() {
    std::string name;

    while (true) {
        std::cout << "Enter customer name: ";
        std::getline(std::cin, name);
        if (!name.empty()) {
            return name;
        }
        std::cout << "Name cannot be empty. Please type a name.\n";
    }
}

// Module 12 - Mock live video, like Tesla computer vision
// No real camera - it shows the job progress in real time, fast, in C++
void showLiveJobVideo(std::string customer, int areaSqFt) {
    std::cout << "LIVE VIDEO: " << customer << " - small area " << areaSqFt << " sq ft" << std::endl;
    std::cout << "Camera on. Showing work in real time to other clients..." << std::endl;
    std::cout << "Work: 25% done..." << std::endl;
    std::cout << "Work: 50% done..." << std::endl;
    std::cout << "Work: 100% done. Job finished." << std::endl;
}


int main()
{
    std::cout << "YardLift Job Manager" << std::endl;
    std::cout << std::endl;

    showLiveJobVideo("Sara", 200);

    std::cout << "Data sizes:" << std::endl;
    std::cout << "int: " << sizeof(int) << " bytes" << std::endl;
    std::cout << "double: " << sizeof(double) << " bytes" << std::endl;
    std::cout << "string: " << sizeof(std::string) << " bytes" << std::endl;
    std::cout << "Job: " << sizeof(Job) << " bytes" << std::endl;
    std::cout << std::endl;

    JobManager manager;

    manager.addJob(Job("Alem", 2, 30.0));
    manager.addJob(Job("Mikel", 3, 25.0));

    Job* first = manager.getJobPointer(0);
    if (first != nullptr) {
        std::cout << "First job, by pointer:" << std::endl;
        first->display();
        std::cout << std::endl;
    }

    int choice = 0;
    while (true) {
        std::cout << "Menu:" << std::endl;
        std::cout << "1. Show all jobs" << std::endl;
        std::cout << "2. Add a new job" << std::endl;
        std::cout << "3. Search for a job" << std::endl;
        std::cout << "4. Save jobs to file" << std::endl;
        std::cout << "5. Exit" << std::endl;
        std::cout << "Choose 1 to 5: ";
        std::cin >> choice;

        if (choice < 1 || choice > 5) {
            std::cout << "Please choose 1 to 5." << std::endl;
            std::cout << std::endl;
            continue;
        }

        if (choice == 5) {
            std::cout << "Goodbye!" << std::endl;
            break;
        }

        switch (choice) {
            case 1: {
                std::cout << "All jobs:" << std::endl;
                manager.displayAll();
                break;
            }
            case 2: {
                std::cout << "\nAdd a new job:\n";
                std::string newName = getNonEmptyName();
                int newHours = getPositiveNumber();
                double newRate = getPositiveDouble();
                manager.addJob(Job(newName, newHours, newRate));
                std::cout << "\nAll jobs after adding:\n";
                manager.displayAll();
                break;
            }
            case 3: {
                std::string searchName = getNonEmptyName();
                int found = manager.binarySearch(searchName);
                if (found != -1) {
                    std::cout << "Found " << searchName << " by binary search." << std::endl;
                    Job* job = manager.getJobPointer(found);
                    if (job != nullptr) {
                        job->display();
                    }
                } else {
                    std::cout << searchName << " not found." << std::endl;
                }
                break;
            }
            case 4: {
                manager.saveToFile("jobs.txt");
                std::cout << "Saved to jobs.txt" << std::endl;
                break;
            }
        }
        std::cout << std::endl;
    }

    return 0;
}    } else {
   std::cout << "Alem not found." << std::endl;
    }
    std::cout << std::endl;

  manager.saveToFile("jobs.txt");
    std::cout << "Saved to jobs.txt" << std::endl;

    JobManager loaded;
    loaded.loadFromFile("jobs.txt");
    std::cout << "Loaded from jobs.txt:" << std::endl;
    loaded.displayAll();

    return 0;
}
