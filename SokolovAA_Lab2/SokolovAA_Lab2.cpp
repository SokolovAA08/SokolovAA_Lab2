#include <iostream>
#include <fstream>
#include <ctime>
#include "SokolovPipe.h"
#include "SokolovStation.h"

using namespace std;


class Logger {
private:
    ofstream logFile;

public:
    Logger() {
        logFile.open("log.txt", ios::app);
        logFile << "\n=== New Session ===" << endl;
    }

    ~Logger() {
        logFile.close();
    }

    void log(const string& message) {
        time_t now = time(0);
        struct tm timeinfo;
        localtime_s(&timeinfo, &now);
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);

        logFile << "[" << buffer << "] " << message << endl;
        cout << "[LOG] " << message << endl;
    }
};

static Logger logger;


void displayMenu() {
    cout << "\n NETWORK MANAGEMENT SYSTEM " << endl;
    cout << "1. Add Pipe" << endl;
    cout << "2. Add Compressor Station" << endl;
    cout << "3. View All Objects" << endl;
    cout << "4. Edit Pipe (by ID)" << endl;
    cout << "5. Edit Compressor Station (by ID)" << endl;
    cout << "6. Search and Batch Edit Pipes" << endl;
    cout << "7. Search Stations" << endl;
    cout << "8. Save to File" << endl;
    cout << "9. Load from File" << endl;
    cout << "0. Exit" << endl;
}

void searchAndEditPipes(PipeManager& pipeManager) {
    cout << "\n=== SEARCH PIPES ===" << endl;
    cout << "1. Search by name" << endl;
    cout << "2. Search by repair status" << endl;
    cout << "0. Cancel" << endl;

    int choice;
    cout << "Choose search method: ";
    cin >> choice;
    cin.ignore();

    set<int> foundPipes;

    switch (choice) {
    case 1: {
        string name;
        cout << "Enter name to search: ";
        getline(cin, name);
        foundPipes = pipeManager.findPipesByName(name);
        logger.log("Search pipes by name '" + name + "': found " + to_string(foundPipes.size()) + " pipes");
        break;
    }
    case 2: {
        int status;
        cout << "Enter repair status (1-Under repair, 0-Operational): ";
        cin >> status;
        cin.ignore();
        foundPipes = pipeManager.findPipesByRepairStatus(status == 1);
        logger.log("Search pipes by repair status: found " + to_string(foundPipes.size()) + " pipes");
        break;
    }
    default:
        return;
    }

    if (foundPipes.empty()) {
        cout << "No pipes found\n";
        return;
    }

    cout << "\nFound " << foundPipes.size() << " pipes:\n";
    pipeManager.batchEditPipes(foundPipes);
}

void searchStations(StationManager& stationManager) {
    cout << "\n=== SEARCH STATIONS ===" << endl;
    cout << "1. Search by name" << endl;
    cout << "2. Search by unused percentage" << endl;
    cout << "0. Cancel" << endl;

    int choice;
    cout << "Choose search method: ";
    cin >> choice;
    cin.ignore();

    set<int> foundStations;

    switch (choice) {
    case 1: {
        string name;
        cout << "Enter name to search: ";
        getline(cin, name);
        foundStations = stationManager.findStationsByName(name);
        logger.log("Search stations by name '" + name + "': found " + to_string(foundStations.size()) + " stations");
        break;
    }
    case 2: {
        double minPercent, maxPercent;
        cout << "Enter minimum unused percentage (0-100): ";
        cin >> minPercent;
        cout << "Enter maximum unused percentage (" << minPercent << "-100): ";
        cin >> maxPercent;
        cin.ignore();
        foundStations = stationManager.findStationsByUnusedPercentage(minPercent, maxPercent);
        logger.log("Search stations by unused percentage: found " + to_string(foundStations.size()) + " stations");
        break;
    }
    default:
        return;
    }

    cout << "\nFound " << foundStations.size() << " stations\n";
    
}

void saveToFile(PipeManager& pipeManager, StationManager& stationManager) {
    string filename;
    cout << "Enter filename to save: ";
    getline(cin, filename);

    if (filename.empty()) {
        filename = "network.txt";
    }

    ofstream file(filename);
    if (!file) {
        cout << "Error creating file!\n";
        return;
    }

    
    file << "NEXT_PIPE_ID " << PipeManager::getNextId() << endl;
    file << "NEXT_STATION_ID " << StationManager::getNextId() << endl;

  
    pipeManager.saveToFile(file);
    stationManager.saveToFile(file);

    file << "END_FILE" << endl;
    file.close();

    logger.log("Saved data to file: " + filename);
    cout << "Data saved to " << filename << endl;
}

void loadFromFile(PipeManager& pipeManager, StationManager& stationManager) {
    string filename;
    cout << "Enter filename to load: ";
    getline(cin, filename);

    if (filename.empty()) {
        filename = "network.txt";
    }

    ifstream file(filename);
    if (!file) {
        cout << "File not found!\n";
        return;
    }

    pipeManager.clear();
    stationManager.clear();

    pipeManager.loadFromFile(file);
    stationManager.loadFromFile(file);

    file.close();

    logger.log("Loaded data from file: " + filename);
    cout << "Data loaded from " << filename << endl;
}

int main() {
    PipeManager pipeManager;
    StationManager stationManager;
    logger.log("Program started");

    while (true) {
        displayMenu();
        cout << "Enter your choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        cin.ignore();

        switch (choice) {
        case 1:
            pipeManager.addPipe();
            logger.log("Added new pipe");
            break;
        case 2:
            stationManager.addStation();
            logger.log("Added new station");
            break;
        case 3:
            pipeManager.displayAll();
            stationManager.displayAll();
            logger.log("Displayed all objects");
            break;
        case 4:
            if (pipeManager.hasPipes()) {
                int id;
                cout << "Enter pipe ID to edit: ";
                cin >> id;
                cin.ignore();
                pipeManager.editPipe(id);
                logger.log("Edited pipe ID " + to_string(id));
            }
            else {
                cout << "No pipes to edit\n";
            }
            break;
        case 5:
            if (stationManager.hasStations()) {
                int id;
                cout << "Enter station ID to edit: ";
                cin >> id;
                cin.ignore();
                stationManager.editStation(id);
                logger.log("Edited station ID " + to_string(id));
            }
            else {
                cout << "No stations to edit\n";
            }
            break;
        case 6:
            if (pipeManager.hasPipes()) {
                searchAndEditPipes(pipeManager);
            }
            else {
                cout << "No pipes to search\n";
            }
            break;
        case 7:
            if (stationManager.hasStations()) {
                searchStations(stationManager);
            }
            else {
                cout << "No stations to search\n";
            }
            break;
        case 8:
            saveToFile(pipeManager, stationManager);
            break;
        case 9:
            loadFromFile(pipeManager, stationManager);
            break;
        case 0:
            logger.log("Program exited");
            cout << "Goodbye!\n";
            return 0;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    }
}