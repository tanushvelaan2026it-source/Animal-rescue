#include <iostream>
#include <string>
using namespace std;

struct Animal {
    int id, age;
    string name, species, health, adopter;
    bool adopted;
};

Animal a[100];
int count = 0;

// Add animal
void addAnimal() {
    int id;
    cout << "Enter Animal ID: ";
    cin >> id;

    for (int i = 0; i < count; i++) {
        if (a[i].id == id) {
            cout << "Animal ID already exists!\n";
            return;
        }
    }

    if (id <= 0 || count >= 100) {
        cout << "Invalid ID or storage full!\n";
        return;
    }

    a[count].id = id;

    cout << "Enter Animal Name: ";
    getline(cin >> ws, a[count].name);

    cout << "Enter Species: ";
    getline(cin, a[count].species);

    cout << "Enter Age: ";
    cin >> a[count].age;

    if (a[count].age < 0) {
        cout << "Invalid age!\n";
        return;
    }

    cout << "Enter Health Condition: ";
    getline(cin >> ws, a[count].health);

    a[count].adopted = false;
    a[count].adopter = "Not Adopted";

    count++;
    cout << "Animal added successfully!\n";
}

// Display all animals
void displayAll() {
    if (count == 0) {
        cout << "No animal records found.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        cout << "\nAnimal ID: " << a[i].id;
        cout << "\nName: " << a[i].name;
        cout << "\nSpecies: " << a[i].species;
        cout << "\nAge: " << a[i].age;
        cout << "\nHealth: " << a[i].health;
        cout << "\nStatus: "
             << (a[i].adopted ? "Adopted" : "Available");
        cout << "\nAdopter: " << a[i].adopter << endl;
    }
}

// Search animal
int search(int id) {
    for (int i = 0; i < count; i++) {
        if (a[i].id == id)
            return i;
    }
    return -1;
}

void searchAnimal() {
    int id;
    cout << "Enter Animal ID: ";
    cin >> id;

    int i = search(id);

    if (i == -1)
        cout << "Animal not found!\n";
    else {
        cout << "\nName: " << a[i].name;
        cout << "\nSpecies: " << a[i].species;
        cout << "\nAge: " << a[i].age;
        cout << "\nHealth: " << a[i].health;
        cout << "\nStatus: "
             << (a[i].adopted ? "Adopted" : "Available");
        cout << "\nAdopter: " << a[i].adopter << endl;
    }
}

// Update animal
void updateAnimal() {
    int id, choice;
    cout << "Enter Animal ID: ";
    cin >> id;

    int i = search(id);

    if (i == -1) {
        cout << "Animal not found!\n";
        return;
    }

    if (a[i].adopted) {
        cout << "Cannot update an adopted animal.\n";
        return;
    }

    cout << "1. Update Name\n";
    cout << "2. Update Species\n";
    cout << "3. Update Age\n";
    cout << "4. Update Health\n";
    cout << "Enter choice: ";
    cin >> choice;

    switch (choice) {
        case 1:
            cout << "Enter New Name: ";
            getline(cin >> ws, a[i].name);
            break;

        case 2:
            cout << "Enter New Species: ";
            getline(cin >> ws, a[i].species);
            break;

        case 3:
            cout << "Enter New Age: ";
            cin >> a[i].age;
            if (a[i].age < 0) {
                cout << "Invalid age!\n";
                a[i].age = 0;
                return;
            }
            break;

        case 4:
            cout << "Enter New Health Condition: ";
            getline(cin >> ws, a[i].health);
            break;

        default:
            cout << "Invalid choice!\n";
            return;
    }

    cout << "Animal details updated successfully!\n";
}

// Adopt animal
void adoptAnimal() {
    int id;
    cout << "Enter Animal ID: ";
    cin >> id;

    int i = search(id);

    if (i == -1) {
        cout << "Animal not found!\n";
        return;
    }

    if (a[i].adopted) {
        cout << "This animal is already adopted!\n";
        return;
    }

    cout << "Enter Adopter Name: ";
    getline(cin >> ws, a[i].adopter);

    a[i].adopted = true;

    cout << "Congratulations! Animal adopted successfully!\n";
}

// Display available animals
void availableAnimals() {
    bool found = false;

    for (int i = 0; i < count; i++) {
        if (!a[i].adopted) {
            cout << "\nID: " << a[i].id;
            cout << "\nName: " << a[i].name;
            cout << "\nSpecies: " << a[i].species << endl;
            found = true;
        }
    }

    if (!found)
        cout << "No available animals found.\n";
}

// Display adopted animals
void adoptedAnimals() {
    bool found = false;

    for (int i = 0; i < count; i++) {
        if (a[i].adopted) {
            cout << "\nID: " << a[i].id;
            cout << "\nName: " << a[i].name;
            cout << "\nAdopter: " << a[i].adopter << endl;
            found = true;
        }
    }

    if (!found)
        cout << "No adopted animals found.\n";
}

// Delete animal
void deleteAnimal() {
    int id;
    cout << "Enter Animal ID: ";
    cin >> id;

    int i = search(id);

    if (i == -1) {
        cout << "Animal not found!\n";
        return;
    }

    for (int j = i; j < count - 1; j++) {
        a[j] = a[j + 1];
    }

    count--;
    cout << "Animal record deleted successfully!\n";
}

// Main function
int main() {
    int choice;

    do {
        cout << "\n===== ANIMAL RESCUE AND ADOPTION SYSTEM =====\n";
        cout << "1. Add Animal\n";
        cout << "2. Display All Animals\n";
        cout << "3. Search Animal\n";
        cout << "4. Update Animal\n";
        cout << "5. Adopt Animal\n";
        cout << "6. Display Available Animals\n";
        cout << "7. Display Adopted Animals\n";
        cout << "8. Delete Animal\n";
        cout << "9. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addAnimal(); break;
            case 2: displayAll(); break;
            case 3: searchAnimal(); break;
            case 4: updateAnimal(); break;
            case 5: adoptAnimal(); break;
            case 6: availableAnimals(); break;
            case 7: adoptedAnimals(); break;
            case 8: deleteAnimal(); break;
            case 9: cout << "Thank you for using the system!\n"; break;
            default: cout << "Invalid menu choice!\n";
        }

    } while (choice != 9);

    return 0;
}
