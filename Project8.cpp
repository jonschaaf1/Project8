
#include <iostream>
#include <string>
using namespace std;

//animal base class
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
class Mammal : public Animal {
public:
    Mammal(string newSpecies, string newGender, int newAge)
        : Animal(newSpecies, newGender, newAge) {
    }
    //mammals reproduce every 12 months
    int getReproductionCycle() const override {
        return 12;
    }
};
class Bird : public Animal {
public:
    Bird(string newSpecies, string newGender, int newAge)
        : Animal(newSpecies, newGender, newAge) {
    }
    //birds reproduce every 9 months
    int getReproductionCycle() const override {
        return 9;
    }
};
class Fish : public Animal {
public:
    Fish(string newSpecies, string newGender, int newAge)
        : Animal(newSpecies, newGender, newAge) {
    }
    //fish reproduce every 6 months
    int getReproductionCycle() const override {
        return 6;
    }
};
int main()
{
    Mammal cat("cat", "female", 12);
    Bird eagle("eagle", "female", 9);
    Fish shark("shark", "male", 6);

    cout << "Cat can reproduce: " << cat.canReproduce() << endl;
    cout << "Eagle can reproduce: " << eagle.canReproduce() << endl;
    cout << "Shark can reproduce: " << shark.canReproduce() << endl;

    return 0;
}


