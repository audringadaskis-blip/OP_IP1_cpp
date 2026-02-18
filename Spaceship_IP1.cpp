#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <assert.h>
#include <stdexcept>

using namespace std;

class Validator {
public:
    static bool isValidSpeed(double speed) {
        return speed > 0;
    }

    static bool isValidFuel(int fuel) {
        return fuel >= 0 && fuel <= 100;
    }
};

class Spaceship {
public:
    int id;
    string name;
    double speed;
    int fuel;

    static int objectCount;
    static int nextId;

public:
    Spaceship(string name, double speed, int fuel) {
        if (!Validator::isValidSpeed(speed)) {
            throw invalid_argument("Speed must be greater than 0.");
        }
        if (!Validator::isValidFuel(fuel)) {
            throw invalid_argument("Fuel percentage must be between 0 and 100.");
        }
        this->name = name;
        this->speed = speed;
        this->fuel = fuel;
        id = 1;
        objectCount++;
    }

    Spaceship(string name, double speed) : Spaceship(name, speed, 0) {}

    ~Spaceship() {objectCount--;}

    int getId() const {return id;}

    string getName() const {return name;}

    void setName(string name) {this->name = name;}

    double getSpeed() const {return speed;}

    void setSpeed(double speed) {
        if (!Validator::isValidSpeed(speed)) {
            throw invalid_argument("Speed must be greater than 0.");
        }
        this->speed = speed;
    }

    int getFuel() const { return fuel;}

    void setFuel(int fuel) {
        if (!Validator::isValidFuel(fuel)) {
            throw invalid_argument("Fuel percentage must be between 0 and 100.");
        }
        this->fuel = fuel;
    }

    string toString() const {
        stringstream ss;
        ss << id << " " << name << " " << speed << " " << fuel;
        return ss.str();
    }

    static int getObjectCount() { return objectCount;}
};

int Spaceship::objectCount = 0;
int Spaceship::nextId = 0;

int main() {
    cout << "TESTS IN PROGRESS..." << endl;

    try {
        assert(Spaceship::getObjectCount() == 0);

        {
            Spaceship ship1("Voyager", 1500.5, 80);
            
            assert(ship1.getName() == "Voyager");
            assert(ship1.getSpeed() == 1500.5);
            assert(ship1.getFuel() == 80);
            assert(ship1.getId() == 1);

            string str = ship1.toString();
            assert(str.find("1 Voyager 1500.5 80") != string::npos);
            
            cout << "Test 1 PASSED" << endl;
        }

        {
            Spaceship ship2("Enterprise", 2000.0, 50);
            
            ship2.setName("Falcon");
            assert(ship2.getName() == "Falcon");
            
            ship2.setSpeed(3000.0);
            assert(ship2.getSpeed() == 3000.0);
            
            ship2.setFuel(100);
            assert(ship2.getFuel() == 100);
            
            cout << "Test 2 PASSED" << endl;
        }

        {
            bool exceptionThrown = false;
            
            try {
                Spaceship badShip("Bad", -10.0, 50); 
            } catch (const invalid_argument&) {
                exceptionThrown = true;
            }
            assert(exceptionThrown);

            Spaceship ship3("Test", 100.0, 50);
            exceptionThrown = false;
            try {
                ship3.setFuel(150); 
            } catch (const invalid_argument&) {
                exceptionThrown = true;
            }
            assert(exceptionThrown);

            cout << "Test 3 PASSED" << endl;
        }

        {
            Spaceship s1("A", 100.0, 50);
            Spaceship s2("B", 100.0, 50);
            
            assert(s2.getId() == s1.getId());
            assert(s1.getId() == s2.getId()); 
            
            cout << "Test 4 PASSED" << endl;
        }

        {
            assert(Spaceship::getObjectCount() == 0); 
            
            vector<Spaceship*> fleet;
            
            fleet.push_back(new Spaceship("Dyn1", 100.0, 50));
            assert(Spaceship::getObjectCount() == 1);
            
            fleet.push_back(new Spaceship("Dyn2", 200.0, 50));
            assert(Spaceship::getObjectCount() == 2);
            
            for (auto ship : fleet) {
                delete ship;
            }
            fleet.clear();
            
            assert(Spaceship::getObjectCount() == 0); 
            
            cout << "Test 5 PASSED" << endl;
        }

        cout << "ALL TESTS PASSED SUCCESSFULLY!" << endl;

    } catch (const exception& e) {
        cerr << "Klaida: " << e.what() << endl;
        return 1;
    }

    return 0;
}