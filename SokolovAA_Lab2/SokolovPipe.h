
#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <set>

struct Pipe {
    int id;
    std::string name;
    double length;
    int diameter;
    bool underRepair;

    Pipe();
    void display() const;
    std::string toString() const;
};

class PipeManager {
private:
    static int nextPipeId;
    std::map<int, Pipe> pipes;

    bool onlyLettersNumbers(const std::string& str);

public:
    PipeManager();

  
    static int getNextId();
    static void resetIdCounter(int startId = 1);

   
    void addPipe();
    void editPipe(int id);
    void deletePipe(int id);
    void displayAll() const;
    bool hasPipes() const;

    
    std::set<int> findPipesByName(const std::string& name) const;
    std::set<int> findPipesByRepairStatus(bool underRepair) const;

  
    void batchEditPipes(const std::set<int>& pipeIds);

   
    const std::map<int, Pipe>& getPipes() const { return pipes; }
    Pipe* getPipe(int id);
    const Pipe* getPipe(int id) const;

    
    void saveToFile(std::ofstream& file) const;
    void loadFromFile(std::ifstream& file);
    void clear() { pipes.clear(); }
}; 
