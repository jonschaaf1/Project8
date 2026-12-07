
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <ctime>    //I need time
#include <cstdlib>  //I need srand 'setup number generator & rand 'get a random number'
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
    //get private values of animals
    string getSpecies() const {
        return species;
    }
    string getGender() const {
        return gender;
    }
    int getAge() const {
        return age;
    }
    //animal aging function
    void ageOneMonth() {
        age++;
    }
    //reproduction cycle from derived class
    virtual int getReproductionCycle() const = 0;
    //determines if an animal can reproduce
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
//derived mammal class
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
//derived bird class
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
//derived fish class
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

//manages the entire animal population
class Ark {
private:
    vector<unique_ptr<Animal>> animals;
    int month;
    int difficultyLevel;
    static const int maxPopulation = 50;

    //animal death rate chance based on difficulty level
    int getDeathChance() const {
        int deathRates[4] = { 1, 3, 5, 10 };

        if (difficultyLevel >= 1 && difficultyLevel <= 4) {
            return deathRates[difficultyLevel - 1];
        }
        return 0;
    }
    //randomly determine if an animal dies
    bool animalDies() const {
        int randomNumber = rand() % 1000 + 1;

        if (randomNumber <= getDeathChance()) {
            return true;
        }
        else {
            return false;
        }
         
    }
    //checks to see if a species can reproduce
    bool canSpeciesSurvive(string species) const {
        int maleCount = 0;
        int femaleCount = 0;

        for (const auto& animal : animals) {
            if (animal->getSpecies() == species) {
                if (animal->getGender() == "male") {
                    maleCount++;
                }
                else if (animal->getGender() == "female") {
                    femaleCount++;
                }
            }
        }
        if (maleCount == 0 || femaleCount == 0) {
            return false;
        }
        else {
            return true;
        }
    }
    //check species survival AND process animal deaths
    bool processAnimalDeaths() {
        int i = 0;
        while (i < static_cast<int>(animals.size())) {
            if (animalDies()) {
                string species = animals[i]->getSpecies();

                cout << "A " << animals[i]->getGender() << " " << species << " has died." << endl;

                animals.erase(animals.begin() + i);

                if (!canSpeciesSurvive(species)) {
                    cout << "Game Over!" << endl;
                    cout << species << " can no longer reproduce." << endl;

                    return false;
                }
            }
            else {
                i++;
            }
        }

        return true;
    }
    //create new animal births
    void createNewborn(string species) {
        string gender;
        int randomNumber = rand() % 2 + 1;

        if (randomNumber == 1) {
            gender = "male";
        }
        else {
            gender = "female";
        }

        if (species == "cat" || species == "dog") {
            animals.push_back(make_unique<Mammal>(species, gender, 0));
        }
        else if (species == "eagle" || species == "parakeet") {
            animals.push_back(make_unique<Bird>(species, gender, 0));
        }
        else if (species == "shark" || species == "goldfish") {
            animals.push_back(make_unique<Fish>(species, gender, 0));
        }
    }
    //processing animal births & random reproduction
    void processAnimalBirths() {
        vector<string> eligibleMothers;

        for (const auto& animal : animals) {
            if (animal->canReproduce()) {
                eligibleMothers.push_back(animal->getSpecies());
            }
        }
        //randomly select mothers when space is available
        while (eligibleMothers.size() > 0 && static_cast<int>(animals.size()) < maxPopulation) {
            int randomNumber = rand() % static_cast<int>(eligibleMothers.size());
            createNewborn(eligibleMothers[randomNumber]) ;
            eligibleMothers.erase(eligibleMothers.begin() + randomNumber);

        }
    }
public:
    //ark intialization
    Ark() {
        month = 0;
        difficultyLevel = 0;
        animals.reserve(maxPopulation);

        //starting mammals
        animals.push_back(make_unique<Mammal>("cat", "male", 0));
        animals.push_back(make_unique<Mammal>("cat", "female", 0));
        animals.push_back(make_unique<Mammal>("dog", "male", 0));
        animals.push_back(make_unique<Mammal>("dog", "female", 0));

        //starting birds
        animals.push_back(make_unique<Bird>("parakeet", "male", 0));
        animals.push_back(make_unique<Bird>("parakeet", "female", 0));
        animals.push_back(make_unique<Bird>("eagle", "male", 0));
        animals.push_back(make_unique<Bird>("eagle", "female", 0));

        //starting fish
        animals.push_back(make_unique<Fish>("shark", "male", 0));
        animals.push_back(make_unique<Fish>("shark", "female", 0));
        animals.push_back(make_unique<Fish>("goldfish", "male", 0));
        animals.push_back(make_unique<Fish>("goldfish", "female", 0));
    }
    //display animal inventory
    void displayInventory() const {
        int animalNumber = 1;

        cout << "___ANIMAL INVENTORY___" << endl;
        cout << "Current Month: " << month << endl;
        cout << "Population: " << animals.size() << endl;

        for (const auto& animal : animals) {
            cout << "Animal number " << animalNumber << ": ";
            cout << "I am a " << animal->getGender();
            cout << " " << animal->getSpecies();
            cout << ", " << animal->getAge();
            cout << " months old." << endl;

            animalNumber++;
        }

        cout << "______________________";

    }
    //advance 1 month, age the animals, process deaths, process births
    bool advanceMonth() {
        month++;

        for (auto& animal : animals) {
            animal->ageOneMonth();
        }
        if (processAnimalDeaths() == false) {
            return false;
        }

        processAnimalBirths();

        return true;
    }
    //get current motnh
    int getMonth() const {
        return month;
    }
    //selecting the game difficulty level menu
    bool selectDifficultyLevel() {
        string choice;
        cout << "_______________________" << endl;
        cout << "Seclect your difficulty level: " << endl;
        cout << "1. Easy (0.1% Animal Death Rate)" << endl;
        cout << "2. Normal (0.3% Animal Death Rate)" << endl;
        cout << "3. Hard (0.5% Animal Death Rate)" << endl;
        cout << "4. Insufferable (1.0 % Animal Death Rate)" << endl;
        cout << "_______________________" << endl;

        while (true) {
            cout << "Enter your selection." << endl;
            cout << "Type 1, 2, 3, or 4." << endl;
            cout << "Selection: ";

            if (!getline(cin, choice)) {
                return false;
            }
            string validChoices[4] = { "1", "2", "3", "4" };

            for (int i = 0; i < 4; i++) {
                if (choice == validChoices[i]) {
                    difficultyLevel = i + 1;
                    return true;
                }
            }
            cout << "Invalid Selection. Please try again." << endl;
        }
    }
};

//in game menu
int getPlayerChoice(int month) {
    string choice;
    string validChoices[3] = { "1","2","3" };

    while (true) {
        cout << "\n" << endl;
        cout << "_______________________" << endl;
        cout << "Current Motnh: " << month << " out of 36." << endl;
        cout << "Please make a seclection." << endl;
        cout << "1. Let another month pass." << endl;
        cout << "2. Check Inventory." << endl;
        cout << "3. Quit." << endl;
        cout << "_______________________" << endl;
        cout << "Selection: ";

        if (!getline(cin, choice)) {
            return 3;
        }

        for (int i = 0; i < 3; i++) {
            if (choice == validChoices[i]) {
                return i + 1;
            }
        }
        cout << "Invalid selection. Please try again." << endl;

     }
}

int main()
{
    //generate random number
    srand(static_cast<unsigned int>(time(0))); 

    Ark ark;

    //select game difficulty
    if (ark.selectDifficultyLevel() == false) {
        return 0;
    }
    ark.displayInventory();

    //player controlled game loop menu
    while (ark.getMonth() < 36) {
        int playerChoice = getPlayerChoice(ark.getMonth());

        if (playerChoice == 1) {
            if (ark.advanceMonth() == false) {
                return 0;
            }
        }
        else if (playerChoice == 2) {
            ark.displayInventory();
        }
        else if (playerChoice == 3) {
            cout << "Thank you for playing!\n" << endl;
            return 0;
        }
    }
    cout << "Congratulations! You have survived 36 months on Noahs Ark and WON!" << endl;

    return 0;
}


