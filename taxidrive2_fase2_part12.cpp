#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <conio.h>
#include <limits>
#include <algorithm>
#include <map>
#include <fstream>
#include <sstream>
using namespace std;

#include "Textable.h" // <-- asegurate que el archivo se llame exactamente así


struct Transaction {
    int id;
    string driver;
    string plate;
    float tarifa;
    int mes;
    int anio;
};

// =====================================================
//  FUNCIONES DEL SISTEMA DE TAXIS
// =====================================================

bool checkForItemInt(const vector<int>& arr, int data);
bool checkForItemString(const vector<string>& arr, const string& data);
void printTable(const vector<int>& taxis, const vector<string>& drivers, const vector<string>& plates);
void moveRowByIndex(vector<int>& fromIds, vector<string>& fromDrv, vector<string>& fromPlt,
                    vector<int>& toIds, vector<string>& toDrv, vector<string>& toPlt,
                    int idx);
vector<struct Transaction> loadTransactionFromFile();
void showAllTransactions();

// =====================================================
//  FASE II - MANEJO DE ARCHIVOS (Parte 1 y 2)
// =====================================================

const string CARS_FILE = "CARS_STORAGE.txt";
const string TRANS_FILE = "TRANSACTION_LOG.txt";

// Formato CARS_STORAGE.txt (una línea por taxi):
// id|driver|plate
void saveCarToFile(int id, const string& driver, const string& plate) {
    ofstream file(CARS_FILE, ios::app);
    if (!file.is_open()) {
        cout << "Error abriendo " << CARS_FILE << " para escritura.\n";
        return;
    }
    file << id << "|" << driver << "|" << plate << "\n";
    file.close();
}

// Carga taxis disponibles al iniciar
void loadCarsFromFile(vector<int>& taxis, vector<string>& drivers, vector<string>& plates) {
    ifstream file(CARS_FILE);
    if (!file.is_open()) {
        // Primera ejecución: crear archivo vacío
        ofstream create(CARS_FILE);
        create.close();
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string part;
        vector<string> parts;
        while (getline(ss, part, '|')) parts.push_back(part);

        if (parts.size() >= 3) {
            taxis.push_back(stoi(parts[0]));
            drivers.push_back(parts[1]);
            plates.push_back(parts[2]);
        }
    }
    file.close();
}

// Formato TRANSACTION_LOG.txt (una línea por viaje):
// id|driver|plate|tarifa|mes|anio
void saveTransactionToFile(int id, const string& driver, const string& plate,
                           float tarifa, int mes, int anio)
{
    ofstream file(TRANS_FILE, ios::app);
    if (!file.is_open()) {
        cout << "Error abriendo " << TRANS_FILE << " para escritura.\n";
        return;
    }
    file << id << "|" << driver << "|" << plate << "|"
         << fixed << setprecision(2) << tarifa << "|"
         << mes << "|" << anio << "\n";
    file.close();
}

// (Opcional para tus compas) Crear archivo si no existe
void ensureTransactionFile() {
    ifstream test(TRANS_FILE);
    if (!test.good()) {
        ofstream create(TRANS_FILE);
        create.close();
    }
}

    vector<Transaction> loadTransactionFromFile() {
        vector<Transaction> trans;

        ifstream file(TRANS_FILE);
        if (!file.is_open()) {
            return trans;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string idStr, driver, plate, tarifaStr, mesStr, anioStr;

            if (getline(ss, idStr, '|') &&
                getline(ss, driver, '|') &&
                getline(ss, plate, '|') &&
                getline(ss, tarifaStr, '|') &&
                getline(ss, mesStr, '|') &&
                getline(ss, anioStr, '|')) 
            {
                Transaction t;
                t.id = stoi(idStr);
                t.driver = driver;
                t.plate = plate;
                t.tarifa = stof(tarifaStr);
                t.mes = stoi(mesStr);
                t.anio = stoi(anioStr);
                trans.push_back(t);
            }
        }
        file.close();
        return trans;
    }

void showAllTransactions() {
    vector<Transaction> transactions = loadTransactionFromFile();

    if (transactions.empty()) {
        cout << "No hay transacciones registradas.\n";
        return;
    }

    TextTable t('-', '|', '+');
    t.add("ID");
    t.add("Driver");
    t.add("Plate");
    t.add("Tarifa (USD)");
    t.add("Mes");
    t.add("Anio");
    t.endOfRow();

    for (const auto& tr : transactions) {
        t.add(to_string(tr.id));
        t.add(tr.driver);
        t.add(tr.plate);
        t.add("$" + to_string(tr.tarifa));
        t.add(to_string(tr.mes));
        t.add(to_string(tr.anio));
        t.endOfRow();
    }

    cout << t << "\n";
}


// Creando estructura para reporte de viajes 



// =====================================================
//  MAIN
// =====================================================

int main() {
    char response = '\0';
    int option;
    int id;
    char confirmation;
    string driverName;
    string plateNumber;

    vector<int> taxis;
    vector<string> drivers;
    vector<string> plates;

    vector<int> nAtaxis;
    vector<string> nAdrivers;
    vector<string> nAplates;

    // ✅ Fase II parte 1: cargar datos permanentes al iniciar
    loadCarsFromFile(taxis, drivers, plates);
    ensureTransactionFile();



    do {
        system("cls");
        cout << "Main menu options:\n\n";
        cout << "\t1. Add New Taxi to standby queue\n";
        cout << "\t2. Check for actual data\n";
        cout << "\t3. Send Taxi to a Client\n";
        cout << "\t4. Check for taxis on routes\n";
        cout << "\t5. Reinsert a taxi to available queue\n";
        cout << "\t6. Ver viajes registrados\n";
        cout << "\t7. Exit program\n\n";
        cout << "Please, input your option: ";
        cin >> option;

        switch (option) {
        case 1:
            do {
                cout << "Taxi ID: ";
                if (!(cin >> id)) {
                    cout << "Invalid input. Please enter a numeric ID.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    continue;
                }
                if (checkForItemInt(taxis, id)) {
                    cout << "Please enter a different ID.\n";
                    continue;
                }
                taxis.push_back(id);
                break;
            } while (true);

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            do {
                cout << "Driver Name: ";
                getline(cin, driverName);
            } while (checkForItemString(drivers, driverName));
            drivers.push_back(driverName);

            do {
                cout << "Plate Number: ";
                getline(cin, plateNumber);
            } while (checkForItemString(plates, plateNumber));
            plates.push_back(plateNumber);

            // ✅ Fase II parte 1: guardar taxi en archivo permanente
            saveCarToFile(id, driverName, plateNumber);
            break;

        case 2:
            printTable(taxis, drivers, plates);
            system("pause");
            break;

        case 3:
            if (taxis.empty()) {
                cout << "No taxis available in the queue.\n";
            } else {
                cout << "The following taxi will be sent:\n";
                cout << "ID: " << taxis[0] << "\nDriver: " << drivers[0]
                     << "\nPlate: " << plates[0] << "\n";
                cout << "Confirm? (Y/N): ";
                cin >> confirmation;

                if (confirmation == 'Y' || confirmation == 'y') {
                    // ✅ Fase II parte 2: pedir info del viaje y guardar en archivo
                    float tarifa;
                    int mes, anio;
                    cout << "Tarifa cobrada (USD): ";
                    while (!(cin >> tarifa) || tarifa < 0) {
                        cout << "Tarifa invalida. Ingrese de nuevo: ";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    }
                    cout << "Mes del viaje (1-12): ";
                    while (!(cin >> mes) || mes < 1 || mes > 12) {
                        cout << "Mes invalido. Ingrese 1-12: ";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    }
                    cout << "Anio del viaje (e.g., 2025): ";
                    while (!(cin >> anio) || anio < 2000) {
                        cout << "Anio invalido. Ingrese de nuevo: ";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    }

                    saveTransactionToFile(taxis[0], drivers[0], plates[0], tarifa, mes, anio);

                    nAtaxis.push_back(taxis[0]);
                    nAdrivers.push_back(drivers[0]);
                    nAplates.push_back(plates[0]);

                    taxis.erase(taxis.begin());
                    drivers.erase(drivers.begin());
                    plates.erase(plates.begin());

                    cout << "Taxi sent successfully.\n";
                } else {
                    cout << "Cancelled.\n";
                }
            }
            system("pause");
            break;

        case 4:
            printTable(nAtaxis, nAdrivers, nAplates);
            system("pause");
            break;

        case 5: {
            if (nAtaxis.empty()) {
                cout << "No taxis to reinsert.\n";
                system("pause");
                break;
            }

            int idToReinsert;
            cout << "Enter ID to reinsert: ";
            cin >> idToReinsert;

            int pos = -1;
            for (int i = 0; i < (int)nAtaxis.size(); i++) {
                if (nAtaxis[i] == idToReinsert) {
                    pos = i;
                    break;
                }
            }

            if (pos == -1) {
                cout << "ID not found.\n";
                system("pause");
                break;
            }

            moveRowByIndex(nAtaxis, nAdrivers, nAplates, taxis, drivers, plates, pos);
            cout << "Taxi reinserted.\n";
            system("pause");
            break;
        }

        case 6:
            showAllTransactions();
            system("pause");
            break;

        case 7:
            cout << "Exiting...\n";
            return 0;

        default:
            cout << "Invalid option.\n";
            system("pause");
            break;
        }

        cout << "Want to continue? (Y/N): ";
        response = getch();

    } while (response == 'Y' || response == 'y');

    return 0;
}

// =====================================================
// FUNCIONES AUXILIARES
// =====================================================

bool checkForItemInt(const vector<int>& arr, int data) {
    for (int val : arr) {
        if (val == data) {
            cout << "Data already registered.\n";
            return true;
        }
    }
    return false;
}

bool checkForItemString(const vector<string>& arr, const string& data) {
    for (const string& val : arr) {
        if (val == data) {
            cout << "Data already registered.\n";
            return true;
        }
    }
    return false;
}

void printTable(const vector<int>& taxis, const vector<string>& drivers, const vector<string>& plates) {
    TextTable t('-', '|', '+');

    t.add("Order");
    t.add("ID");
    t.add("Driver Name");
    t.add("Plate Number");
    t.endOfRow();

    for (int i = 0; i < (int)taxis.size(); i++) {
        t.add(to_string(i + 1));
        t.add(to_string(taxis[i]));
        t.add(drivers[i]);
        t.add(plates[i]);
        t.endOfRow();
    }

    t.setAlignment(2, TextTable::Alignment::RIGHT);
    cout << t;
}

void moveRowByIndex(vector<int>& fromIds, vector<string>& fromDrv, vector<string>& fromPlt,
                    vector<int>& toIds, vector<string>& toDrv, vector<string>& toPlt,
                    int idx)
{
    toIds.push_back(fromIds[idx]);
    toDrv.push_back(fromDrv[idx]);
    toPlt.push_back(fromPlt[idx]);

    fromIds.erase(fromIds.begin() + idx);
    fromDrv.erase(fromDrv.begin() + idx);
    fromPlt.erase(fromPlt.begin() + idx);
}
