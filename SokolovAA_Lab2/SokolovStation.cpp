#include "SokolovStation.h"
#include <iomanip>
#include <limits>
#include <cctype>

int StationManager::nextStationId = 1;

CompressorStation::CompressorStation() :
    id(0), totalWorkshops(0), workingWorkshops(0), stationClass(0) {
}

void CompressorStation::display() const {
    double efficiency = 0;
    if (totalWorkshops > 0) {
        efficiency = (static_cast<double>(workingWorkshops) / totalWorkshops) * 100;
    }

    std::cout << "\nCompressor Station ID: " << id
        << "\nName: " << name
        << "\nTotal Workshops: " << totalWorkshops
        << "\nWorking Workshops: " << workingWorkshops
        << "\nStation Class: " << stationClass
        << "\nEfficiency: " << std::fixed << std::setprecision(1) << efficiency << "%\n";
    std::cout.unsetf(std::ios::fixed);
}

std::string CompressorStation::toString() const {
    double efficiency = (totalWorkshops > 0) ?
        (static_cast<double>(workingWorkshops) / totalWorkshops) * 100 : 0;
    return "Station ID: " + std::to_string(id) + ", Name: " + name +
        ", Workshops: " + std::to_string(workingWorkshops) + "/" +
        std::to_string(totalWorkshops) + ", Efficiency: " +
        std::to_string(efficiency) + "%, Class: " + std::to_string(stationClass);
}

double CompressorStation::getUnusedPercentage() const {
    if (totalWorkshops == 0) return 100.0;
    return 100.0 * (totalWorkshops - workingWorkshops) / totalWorkshops;
}


StationManager::StationManager() {}

int StationManager::getNextId() {
    return nextStationId++;
}

void StationManager::resetIdCounter(int startId) {
    nextStationId = startId;
}

bool StationManager::onlyLettersNumbers(const std::string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!std::isalnum(c) && c != ' ') {
            return false;
        }
    }
    return true;
}

void StationManager::addStation() {
    CompressorStation station;
    station.id = getNextId();

    while (true) {
        std::cout << "Enter station name: ";
        std::getline(std::cin, station.name);
        if (onlyLettersNumbers(station.name) && !station.name.empty()) break;
        std::cout << "Invalid input. Use only letters and numbers.\n";
    }

    std::cout << "Enter total workshops (1-100): ";
    while (!(std::cin >> station.totalWorkshops) || station.totalWorkshops < 1 || station.totalWorkshops > 100) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter total workshops (1-100): ";
    }

    std::cout << "Enter working workshops (0-" << station.totalWorkshops << "): ";
    while (!(std::cin >> station.workingWorkshops) ||
        station.workingWorkshops < 0 ||
        station.workingWorkshops > station.totalWorkshops) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter working workshops (0-" << station.totalWorkshops << "): ";
    }

    std::cout << "Enter station class (1-10): ";
    while (!(std::cin >> station.stationClass) || station.stationClass < 1 || station.stationClass > 10) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter station class (1-10): ";
    }
    std::cin.ignore();

    stations[station.id] = station;

    std::cout << "Station added successfully (ID: " << station.id << ")!\n";
}

void StationManager::editStation(int id) {
    auto it = stations.find(id);
    if (it == stations.end()) {
        std::cout << "Station not found\n";
        return;
    }

    std::cout << "\nEditing station ID " << id << ":\n";
    it->second.display();

    std::cout << "\nEdit options:\n"
        << "1. Change working workshops\n"
        << "2. Change name\n"
        << "3. Delete station\n"
        << "0. Cancel\n"
        << "Choose action: ";

    int choice;
    std::cin >> choice;
    std::cin.ignore();

    switch (choice) {
    case 1: {
        int newWorking;
        std::cout << "Enter number of working workshops (0-" << it->second.totalWorkshops << "): ";
        std::cin >> newWorking;
        std::cin.ignore();

        if (newWorking >= 0 && newWorking <= it->second.totalWorkshops) {
            it->second.workingWorkshops = newWorking;
            std::cout << "Working workshops updated\n";
        }
        else {
            std::cout << "Invalid number\n";
        }
        break;
    }
    case 2: {
        std::string newName;
        std::cout << "Enter new name: ";
        std::getline(std::cin, newName);

        if (onlyLettersNumbers(newName) && !newName.empty()) {
            it->second.name = newName;
            std::cout << "Name changed\n";
        }
        else {
            std::cout << "Invalid name\n";
        }
        break;
    }
    case 3:
        std::cout << "Are you sure you want to delete this station? (y/n): ";
        char confirm;
        std::cin >> confirm;
        std::cin.ignore();

        if (std::tolower(confirm) == 'y') {
            stations.erase(it);
            std::cout << "Station deleted\n";
        }
        break;
    default:
        std::cout << "Edit cancelled\n";
    }
}

void StationManager::deleteStation(int id) {
    if (stations.erase(id)) {
        std::cout << "Station deleted\n";
    }
    else {
        std::cout << "Station not found\n";
    }
}

void StationManager::displayAll() const {
    std::cout << "\n=== COMPRESSOR STATIONS ===" << std::endl;
    if (stations.empty()) {
        std::cout << "No stations\n";
    }
    else {
        for (const auto& pair : stations) {
            pair.second.display();
        }
    }
}

bool StationManager::hasStations() const {
    return !stations.empty();
}

std::set<int> StationManager::findStationsByName(const std::string& name) const {
    std::set<int> result;
    for (const auto& pair : stations) {
        if (pair.second.name.find(name) != std::string::npos) {
            result.insert(pair.first);
        }
    }
    return result;
}

std::set<int> StationManager::findStationsByUnusedPercentage(double minPercent, double maxPercent) const {
    std::set<int> result;
    for (const auto& pair : stations) {
        double unused = pair.second.getUnusedPercentage();
        if (unused >= minPercent && unused <= maxPercent) {
            result.insert(pair.first);
        }
    }
    return result;
}

CompressorStation* StationManager::getStation(int id) {
    auto it = stations.find(id);
    return (it != stations.end()) ? &it->second : nullptr;
}

const CompressorStation* StationManager::getStation(int id) const {
    auto it = stations.find(id);
    return (it != stations.end()) ? &it->second : nullptr;
}

void StationManager::saveToFile(std::ofstream& file) const {
    file << "STATIONS_COUNT " << stations.size() << std::endl;
    for (const auto& pair : stations) {
        file << "STATION " << pair.second.id << " "
            << pair.second.name << " "
            << pair.second.totalWorkshops << " "
            << pair.second.workingWorkshops << " "
            << pair.second.stationClass << std::endl;
    }
}

void StationManager::loadFromFile(std::ifstream& file) {
    stations.clear();
    std::string type;
    int maxId = 0;

    while (file >> type && type != "END_FILE") {
        if (type == "STATION") {
            CompressorStation station;
            file >> station.id >> station.name >> station.totalWorkshops >> station.workingWorkshops >> station.stationClass;
            stations[station.id] = station;
            if (station.id > maxId) maxId = station.id;
        }
        else if (type == "NEXT_STATION_ID") {
            int nextId;
            file >> nextId;
            resetIdCounter(nextId);
        }
    }

    
    if (maxId > 0 && nextStationId <= maxId) {
        resetIdCounter(maxId + 1);
    }
}