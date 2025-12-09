#include "SokolovPipe.h"
#include <iomanip>
#include <limits>
#include <cctype>

int PipeManager::nextPipeId = 1;

Pipe::Pipe() : id(0), length(0), diameter(0), underRepair(false) {}

void Pipe::display() const {
    std::cout << "\nPipe ID: " << id
        << "\nName: " << name
        << "\nLength: " << length << " km"
        << "\nDiameter: " << diameter << " mm"
        << "\nUnder Repair: " << (underRepair ? "Yes" : "No") << "\n";
}

std::string Pipe::toString() const {
    return "Pipe ID: " + std::to_string(id) + ", Name: " + name +
        ", Length: " + std::to_string(length) + " km, Diameter: " +
        std::to_string(diameter) + " mm, Under Repair: " +
        (underRepair ? "Yes" : "No");
}


PipeManager::PipeManager() {}

int PipeManager::getNextId() {
    return nextPipeId++;
}

void PipeManager::resetIdCounter(int startId) {
    nextPipeId = startId;
}

bool PipeManager::onlyLettersNumbers(const std::string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!std::isalnum(c) && c != ' ') {
            return false;
        }
    }
    return true;
}

void PipeManager::addPipe() {
    Pipe pipe;
    pipe.id = getNextId();

    while (true) {
        std::cout << "Enter pipe name: ";
        std::getline(std::cin, pipe.name);
        if (onlyLettersNumbers(pipe.name) && !pipe.name.empty()) break;
        std::cout << "Invalid input. Use only letters and numbers.\n";
    }

    std::cout << "Enter length (0.1-10000.0 km): ";
    while (!(std::cin >> pipe.length) || pipe.length < 0.1 || pipe.length > 10000.0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter length (0.1-10000.0 km): ";
    }
    std::cin.ignore();

    std::cout << "Enter diameter (10-2000 mm): ";
    while (!(std::cin >> pipe.diameter) || pipe.diameter < 10 || pipe.diameter > 2000) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter diameter (10-2000 mm): ";
    }
    std::cin.ignore();

    pipe.underRepair = false;
    pipes[pipe.id] = pipe;

    std::cout << "Pipe added successfully (ID: " << pipe.id << ")!\n";
}

void PipeManager::editPipe(int id) {
    auto it = pipes.find(id);
    if (it == pipes.end()) {
        std::cout << "Pipe not found\n";
        return;
    }

    std::cout << "\nEditing pipe ID " << id << ":\n";
    it->second.display();

    std::cout << "\nEdit options:\n"
        << "1. Toggle repair status\n"
        << "2. Change name\n"
        << "3. Delete pipe\n"
        << "0. Cancel\n"
        << "Choose action: ";

    int choice;
    std::cin >> choice;
    std::cin.ignore();

    switch (choice) {
    case 1:
        it->second.underRepair = !it->second.underRepair;
        std::cout << "Repair status changed\n";
        break;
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
        std::cout << "Are you sure you want to delete this pipe? (y/n): ";
        char confirm;
        std::cin >> confirm;
        std::cin.ignore();

        if (std::tolower(confirm) == 'y') {
            pipes.erase(it);
            std::cout << "Pipe deleted\n";
        }
        break;
    default:
        std::cout << "Edit cancelled\n";
    }
}

void PipeManager::deletePipe(int id) {
    if (pipes.erase(id)) {
        std::cout << "Pipe deleted\n";
    }
    else {
        std::cout << "Pipe not found\n";
    }
}

void PipeManager::displayAll() const {
    std::cout << "\n=== PIPES ===" << std::endl;
    if (pipes.empty()) {
        std::cout << "No pipes\n";
    }
    else {
        for (const auto& pair : pipes) {
            pair.second.display();
        }
    }
}

bool PipeManager::hasPipes() const {
    return !pipes.empty();
}

std::set<int> PipeManager::findPipesByName(const std::string& name) const {
    std::set<int> result;
    for (const auto& pair : pipes) {
        if (pair.second.name.find(name) != std::string::npos) {
            result.insert(pair.first);
        }
    }
    return result;
}

std::set<int> PipeManager::findPipesByRepairStatus(bool underRepair) const {
    std::set<int> result;
    for (const auto& pair : pipes) {
        if (pair.second.underRepair == underRepair) {
            result.insert(pair.first);
        }
    }
    return result;
}

void PipeManager::batchEditPipes(const std::set<int>& pipeIds) {
    if (pipeIds.empty()) {
        std::cout << "No pipes selected\n";
        return;
    }

    std::cout << "\nSelected " << pipeIds.size() << " pipes:\n";
    for (int id : pipeIds) {
        auto it = pipes.find(id);
        if (it != pipes.end()) {
            std::cout << "ID: " << id << " - " << it->second.name << std::endl;
        }
    }

    std::cout << "\n1. Edit all selected pipes\n"
        << "2. Select specific pipes to edit\n"
        << "0. Cancel\n"
        << "Choose action: ";

    int choice;
    std::cin >> choice;
    std::cin.ignore();

    if (choice == 0) return;

    std::set<int> pipesToEdit;
    if (choice == 1) {
        pipesToEdit = pipeIds;
    }
    else if (choice == 2) {
        std::cout << "Enter pipe IDs to edit (separated by spaces, 0 to finish):\n";
        int id;
        while (std::cin >> id && id != 0) {
            if (pipeIds.find(id) != pipeIds.end()) {
                pipesToEdit.insert(id);
            }
            else {
                std::cout << "ID " << id << " is not in search results\n";
            }
        }
        std::cin.ignore();
    }

    if (pipesToEdit.empty()) {
        std::cout << "No pipes selected for editing\n";
        return;
    }

    std::cout << "\nEdit options:\n"
        << "1. Toggle repair status\n"
        << "2. Change name\n"
        << "3. Delete pipes\n"
        << "0. Cancel\n"
        << "Choose action: ";

    std::cin >> choice;
    std::cin.ignore();

    switch (choice) {
    case 1: {
        bool newStatus;
        std::cout << "Set repair status (1-Repair, 0-Operational): ";
        std::cin >> newStatus;
        std::cin.ignore();

        for (int id : pipesToEdit) {
            auto it = pipes.find(id);
            if (it != pipes.end()) {
                it->second.underRepair = newStatus;
            }
        }
        std::cout << "Updated " << pipesToEdit.size() << " pipes\n";
        break;
    }
    case 2: {
        std::string newName;
        std::cout << "Enter new name for all pipes: ";
        std::getline(std::cin, newName);

        if (!onlyLettersNumbers(newName) || newName.empty()) {
            std::cout << "Invalid name\n";
            break;
        }

        for (int id : pipesToEdit) {
            auto it = pipes.find(id);
            if (it != pipes.end()) {
                it->second.name = newName;
            }
        }
        std::cout << "Updated " << pipesToEdit.size() << " pipes\n";
        break;
    }
    case 3: {
        std::cout << "Are you sure you want to delete " << pipesToEdit.size() << " pipes? (y/n): ";
        char confirm;
        std::cin >> confirm;
        std::cin.ignore();

        if (std::tolower(confirm) == 'y') {
            for (int id : pipesToEdit) {
                pipes.erase(id);
            }
            std::cout << "Deleted " << pipesToEdit.size() << " pipes\n";
        }
        break;
    }
    default:
        std::cout << "Edit cancelled\n";
    }
}

Pipe* PipeManager::getPipe(int id) {
    auto it = pipes.find(id);
    return (it != pipes.end()) ? &it->second : nullptr;
}

const Pipe* PipeManager::getPipe(int id) const {
    auto it = pipes.find(id);
    return (it != pipes.end()) ? &it->second : nullptr;
}

void PipeManager::saveToFile(std::ofstream& file) const {
    file << "PIPES_COUNT " << pipes.size() << std::endl;
    for (const auto& pair : pipes) {
        file << "PIPE " << pair.second.id << " "
            << pair.second.name << " "
            << pair.second.length << " "
            << pair.second.diameter << " "
            << pair.second.underRepair << std::endl;
    }
}

void PipeManager::loadFromFile(std::ifstream& file) {
    pipes.clear();
    std::string type;
    int maxId = 0;

    while (file >> type && type != "STATIONS_COUNT") {
        if (type == "PIPE") {
            Pipe pipe;
            file >> pipe.id >> pipe.name >> pipe.length >> pipe.diameter >> pipe.underRepair;
            pipes[pipe.id] = pipe;
            if (pipe.id > maxId) maxId = pipe.id;
        }
        else if (type == "NEXT_PIPE_ID") {
            int nextId;
            file >> nextId;
            resetIdCounter(nextId);
        }
    }

    
    if (maxId > 0 && nextPipeId <= maxId) {
        resetIdCounter(maxId + 1);
    }
}