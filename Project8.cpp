
#include <iostream>
#include <string>
using namespace std;

class Animal {
private:
    string species;
    string gender;
    int age;

public:
    //default constructor
    Animal() {
        species = "none";
        gender = "none";
        age = 0;
    }
    //parameterized constructor
    Animal(string newSpecies, string newGender, int newAge) {
        species = newSpecies;
        gender = newGender;
        age = newAge;
    }
    //get private values
    string getSpecies() const {
        return species;
    }
    string getGender() const {
        return gender;
    }
    int getAge() const {
        return age;
    }
    //aging function
    void ageOneMonth() {
        age++;
    }
    //reproduction cycle from derived class
    virtual int getReproductionCycle() const = 0;
    //determine if an animal can reproduce
    bool canReproduce() const {
        if (gender == "female" && age > 0 && age % getReproductionCycle() == 0) {
            return true;
        }
        else {
            return false;
        }
    }
    //safe destruction through animal pointers
    virtual ~Animal() {
    }
};
int main()
{
    ;
}


