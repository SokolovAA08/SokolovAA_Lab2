#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <set>

struct CompressorStation {
    int id;
    std::string name;
    int totalWorkshops;
    int workingWorkshops;
    int stationClass;

    CompressorStation();
    void display() const;
    std::string toString() const;
    double getUnusedPercentage() const;
};

class StationManager {
private:
    static int nextStationId;
    std::map<int, CompressorStation> stations;

    bool onlyLettersNumbers(const std::string& str);

public:
    StationManager();

    
    static int getNextId();
    static void resetIdCounter(int startId = 1);

    
    void addStation();
    void editStation(int id);
    void deleteStation(int id);
    void displayAll() const;
    bool hasStations() const;

    
    std::set<int> findStationsByName(const std::string& name) const;
    std::set<int> findStationsByUnusedPercentage(double minPercent, double maxPercent) const;

   
    const std::map<int, CompressorStation>& getStations() const { return stations; }
    CompressorStation* getStation(int id);
    const CompressorStation* getStation(int id) const;

  
    void saveToFile(std::ofstream& file) const;
    void loadFromFile(std::ifstream& file);
    void clear() { stations.clear(); }
};
