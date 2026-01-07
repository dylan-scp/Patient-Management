#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <cstdlib>
#include <iomanip>
using namespace std;

using namespace std;


struct Patient {
    int id;
    string name;
    int age;
    string gender;
    string disease;
    Patient* next;  
};


void diseaseMenu();  
void medicalRecordMenu();
void patientMenu(Patient*& patientList);
void findPatient(Patient*& patientList);
void arrangePatient(Patient*& patientList);
void queryPatient(Patient*& patientList);
void calculatePatient(Patient*& patientList);

Patient* createPatient(int id, string name, int age, string gender, string disease) {
    Patient* newPatient = new Patient();
    newPatient->id = id;
    newPatient->name = name;
    newPatient->age = age;
    newPatient->gender = gender;
    newPatient->disease = disease;
    newPatient->next = NULL;
    return newPatient;
}


void addPatient(Patient*& head, int id, const string& name, int age, const string& gender, const string& disease) {
    Patient* newPatient = createPatient(id, name, age, gender, disease);
    if (!head) {
        head = newPatient; 
    } else {
        Patient* temp = head;
        while (temp->next) {  
            temp = temp->next;
        }
        temp->next = newPatient;  
    }
}
void savePatientsToFile(Patient* head, const string& filename) {
    ofstream fout(filename.c_str());
    while (head) {
        fout << head->id << "," << head->name << "," << head->age << "," << head->gender << "," << head->disease << endl;
        head = head->next;  
    }
    fout.close();  
}
void loadPatientsFromFile(Patient*& head, const string& filename) {
    ifstream in(filename.c_str());
    string line;
    while (getline(in, line)) {
        int id, age;
        string name, gender, disease;
        size_t pos = 0;

        pos = line.find(",");
        id = atoi(line.substr(0, pos).c_str());  
        line.erase(0, pos + 1);

        pos = line.find(",");
        name = line.substr(0, pos);
        line.erase(0, pos + 1);

        pos = line.find(",");
        age = atoi(line.substr(0, pos).c_str());  
        line.erase(0, pos + 1);

        pos = line.find(",");
        gender = line.substr(0, pos);
        disease = line.substr(pos + 1);

        addPatient(head, id, name, age, gender, disease);  
    }
    in.close();  
}


void printPatients(Patient* head) {
    if (head ==  NULL) {
        cout << "Danh sach benh nhan rong!" << endl;
        return;
    }
    Patient* temp = head;
    while (temp !=  NULL) {
        cout << "ID: " << temp->id << ", Ten benh nhan: " << temp->name << ", So tuoi: " << temp->age
             << ", Gioi tinh: " << temp->gender << ", Benh ly: " << temp->disease << endl;
        temp = temp->next;
    }
}


void editPatient(Patient*& head) {
    int id;
    cout << "Nhap ID benh nhan can sua: ";
    cin >> id;  
    cin.ignore();  

    Patient* current = head;  
    while (current != NULL) {
        if (current->id == id) { 
            cout << "Nhap ten moi: ";
            getline(cin, current->name);
            cout << "Nhap tuoi moi: ";
            cin >> current->age;
            cin.ignore();
            cout << "Nhap gioi tinh moi: ";
            getline(cin, current->gender);
            cout << "Nhap benh moi: ";
            getline(cin, current->disease);
            cout << "Sua thong tin thanh cong.\n";
            return;
        }
        current = current->next;  
    }
    cout << "Khong tim thay benh nhan co ID tren.\n";
}

void deletePatient(Patient*& head) {
    int id;  
    cout << "Nhap ID benh nhan can xoa: ";
    cin >> id;  
    cin.ignore();  

    Patient* current = head;
    Patient* previous = NULL;

    while (current != NULL) {
        if (current->id == id) {  
            if (previous == NULL) {
                head = current->next; 
            } else {
                previous->next = current->next;  
            }
            delete current;  
            cout << "Da xoa benh nhan co ID: " << id << "\n";
            return;
        }
        previous = current;  
        current = current->next;  
    }
    cout << "Khong tim thay benh nhan co ID tren.\n"; 
}

Patient* searchPatientByID(Patient* head, int id) {
    Patient* temp = head;
    while (temp !=  NULL) {
        if (temp->id == id) {
            return temp;
        }
        temp = temp->next;
    }
    return  NULL;
}

Patient* searchPatientByName(Patient* patientList, const string& name) {
    Patient* current = patientList;
    while (current != NULL) {
        if (current->name == name) {
            return current;
        }
        current = current->next;
    }
    return NULL; // Không tìm th?y
}

void sortPatientsByAgeAscending(Patient* head) {
    if (head == NULL) return;
    
    bool swapped;
    do {
        swapped = false;
        Patient* current = head;
        while (current != NULL && current->next != NULL) {
            if (current->age > current->next->age) {
                swap(current->id, current->next->id);
                swap(current->name, current->next->name);
                swap(current->age, current->next->age);
                swap(current->gender, current->next->gender);
                swap(current->disease, current->next->disease);
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
}

void sortPatientsByAgeDescending(Patient* head) {
    if (head == NULL) return;
    
    bool swapped;
    do {
        swapped = false;
        Patient* current = head;
        while (current != NULL && current->next != NULL) {
            if (current->age < current->next->age) {
                swap(current->id, current->next->id);
                swap(current->name, current->next->name);
                swap(current->age, current->next->age);
                swap(current->gender, current->next->gender);
                swap(current->disease, current->next->disease);
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
}

void sortPatientsByNameAscending(Patient* head) {
    if (head == NULL) return;

    bool swapped;
    do {
        swapped = false;
        Patient* current = head;
        while (current != NULL && current->next != NULL) {
            if (current->name > current->next->name) {
                int tempId = current->id;
                string tempName = current->name;
                int tempAge = current->age;
                string tempGender = current->gender;
                string tempDisease = current->disease;

                current->id = current->next->id;
                current->name = current->next->name;
                current->age = current->next->age;
                current->gender = current->next->gender;
                current->disease = current->next->disease;

                current->next->id = tempId;
                current->next->name = tempName;
                current->next->age = tempAge;
                current->next->gender = tempGender;
                current->next->disease = tempDisease;

                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
}


void sortPatientsByNameDescending(Patient* head) {
    if (head == NULL) return;

    bool swapped;
    do {
        swapped = false;
        Patient* current = head;
        while (current != NULL && current->next != NULL) {
            if (current->name < current->next->name) {
                int tempId = current->id;
                string tempName = current->name;
                int tempAge = current->age;
                string tempGender = current->gender;
                string tempDisease = current->disease;

                current->id = current->next->id;
                current->name = current->next->name;
                current->age = current->next->age;
                current->gender = current->next->gender;
                current->disease = current->next->disease;

                current->next->id = tempId;
                current->next->name = tempName;
                current->next->age = tempAge;
                current->next->gender = tempGender;
                current->next->disease = tempDisease;

                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
}


void findOldestPatient(Patient* patientList) {
    if (patientList == NULL) {
        cout << "Danh sach benh nhan rong.\n";
        return;
    }

    Patient* oldest = patientList;
    Patient* current = patientList->next;
    
    while (current != NULL) {
        if (current->age > oldest->age) {
            oldest = current;
        }
        current = current->next;
    }
    
    cout << "Benh nhan co tuoi cao nhat la: " << oldest->name << " - Tuoi: " << oldest->age << endl;
}

void findYoungestPatient(Patient* patientList) {
    if (patientList == NULL) {
        cout << "Danh sach benh nhan rong.\n";
        return;
    }

    Patient* youngest = patientList;
    Patient* current = patientList->next;
    
    while (current != NULL) {
        if (current->age < youngest->age) {
            youngest = current;
        }
        current = current->next;
    }
    
    cout << "Benh nhan co tuoi thap nhat la: " << youngest->name << " - Tuoi: " << youngest->age << endl;
}

void findOldestMalePatient(Patient* patientList) {
    if (patientList == NULL) {
        cout << "Danh sach benh nhan rong.\n";
        return;
    }

    Patient* oldestMale = NULL;
    Patient* current = patientList;

    while (current != NULL) {
        if (current->gender == "Nam") {
            if (oldestMale == NULL || current->age > oldestMale->age) {
                oldestMale = current;
            }
        }
        current = current->next;
    }

    if (oldestMale != NULL) {
        cout << "Benh nhan Nam co tuoi cao nhat la: " << oldestMale->name
             << " - Tuoi: " << oldestMale->age << endl;
    } else {
        cout << "Khong co benh nhan Nam trong danh sach.\n";
    }
}

void findOldestFemalePatient(Patient* patientList) {
    Patient* oldest = NULL;
    Patient* current = patientList;

    while (current != NULL) {
        if (current->gender == "Nu") {
            if (oldest == NULL || current->age > oldest->age) {
                oldest = current;
            }
        }
        current = current->next;
    }

    if (oldest != NULL) {
        cout << "Benh nhan Nu co tuoi cao nhat la: " << oldest->name
             << " - Tuoi: " << oldest->age << endl;
    } else {
        cout << "Khong co benh nhan Nu trong danh sach.\n";
    }
}


void countPatientsAndAverageAge(Patient* patientList) {
    if (patientList == NULL) {
        cout << "Danh sach benh nhan rong.\n";
        return;
    }

    int totalPatients = 0;
    int totalAge = 0;
    Patient* current = patientList;
    
    while (current != NULL) {
        totalPatients++;
        totalAge += current->age;
        current = current->next;
    }

    if (totalPatients > 0) {
        float averageAge = static_cast<float>(totalAge) / totalPatients;
        cout << "Tong so benh nhan: " << totalPatients << endl;
        cout << "Tuoi trung binh: " << averageAge << endl;
    } else {
        cout << "Khong co benh nhan trong danh sach.\n";
    }
}

void countMalePatients(Patient* list) {
    int count = 0;
    Patient* current = list;
    while (current != NULL) {
        if (current->gender == "Nam") count++;
        current = current->next;
    }
    cout << "Tong so benh nhan gioi tinh Nam: " << count << endl;
}

void countFemalePatients(Patient* list) {
    int count = 0;
    Patient* current = list;
    while (current != NULL) {
        if (current->gender == "Nu") count++;
        current = current->next;
    }
    cout << "Tong so benh nhan gioi tinh Nu: " << count << endl;
}

void averageAgeMale(Patient* list) {
    int totalAge = 0, count = 0;
    Patient* current = list;
    while (current != NULL) {
        if (current->gender == "Nam") {
            totalAge += current->age;
            count++;
        }
        current = current->next;
    }
    if (count > 0)
        cout << "Tuoi trung binh cua benh nhan Nam: " << fixed << setprecision(2)
             << (float)totalAge / count << endl;
    else
        cout << "Khong co benh nhan Nam.\n";
}

void averageAgeFemale(Patient* list) {
    int totalAge = 0, count = 0;
    Patient* current = list;
    while (current != NULL) {
        if (current->gender == "Nu") {
            totalAge += current->age;
            count++;
        }
        current = current->next;
    }
    if (count > 0)
        cout << "Tuoi trung binh cua benh nhan Nu: " << fixed << setprecision(2)
             << (float)totalAge / count << endl;
    else
        cout << "Khong co benh nhan Nu.\n";
}



void countPatientsByAgeGroup(Patient* patientList) {
    int group1 = 0, group2 = 0, group3 = 0, group4 = 0, group5 = 0;

    Patient* current = patientList;
    
    while (current != NULL) {
        if (current->age <= 20) {
            group1++;
        } else if (current->age <= 40) {
            group2++;
        } else if (current->age <= 60) {
            group3++;
        } else if (current->age <= 80) {
            group4++;
        } else {
            group5++;
        }
        current = current->next;
    }

    cout << "So benh nhan duoi 0-20 tuoi: " << group1 << endl;
    cout << "So benh nhan duoi 20-40 tuoi: " << group2 << endl;
    cout << "So benh nhan duoi 40-60 tuoi: " << group3 << endl;
    cout << "So benh nhan duoi 60-80 tuoi: " << group4 << endl;
    cout << "So benh nhan duoi 80-100 tuoi: " << group5 << endl;
}


struct MedicalRecord {
    string patientName;
    string disease;
    string doctorName;
    string date;
    MedicalRecord* next;  
};

MedicalRecord* medicalRecordList = NULL;

void loadMedicalRecordsFromFile(MedicalRecord*& medicalRecordList, const string& filename) {
    ifstream file(filename.c_str()); 
    if (!file) {
        cout << "Khong the mo file de doc danh sach phieu kham.\n";
        return;
    }

    while (true) {
        MedicalRecord* newRecord = new MedicalRecord;

        if (!getline(file, newRecord->patientName)) break;
        if (!getline(file, newRecord->disease)) break;
        if (!getline(file, newRecord->doctorName)) break;
        if (!getline(file, newRecord->date)) break;

        newRecord->next = medicalRecordList;
        medicalRecordList = newRecord;
    }

    file.close();
}




void saveMedicalRecordsToFile(MedicalRecord* medicalRecordList, const string& filename) {
    ofstream file(filename.c_str(), ios::trunc);  
    if (!file) {
        cout << "Khong the mo file de ghi danh sach phieu kham.\n";
        return;
    }

    MedicalRecord* current = medicalRecordList;
    while (current != NULL) {
        file << current->patientName << endl;
        file << current->disease << endl;
        file << current->doctorName << endl;
        file << current->date << endl;
        current = current->next;
    }

    file.close();
}




void printMedicalRecords() {
    if (medicalRecordList == NULL) {
        cout << "Danh sach phieu kham rong.\n";
        return;
    }

    MedicalRecord* current = medicalRecordList;
    int index = 1;
    while (current != NULL) {
        cout << "Phieu kham " << index << ":\n";
        cout << "Ten benh nhan: " << current->patientName << endl;
        cout << "Benh: " << current->disease << endl;
        cout << "Bac si: " << current->doctorName << endl;
        cout << "Ngay kham: " << current->date << endl;
        cout << "-----------------------------\n";
        current = current->next;
        index++;
    }
}

void addMedicalRecord() {
    MedicalRecord* newRecord = new MedicalRecord;

    cout << "Nhap ten benh nhan: ";
    cin.ignore();  
    getline(cin, newRecord->patientName);

    cout << "Nhap ten benh: ";
    getline(cin, newRecord->disease);

    cout << "Nhap ten bac si: ";
    getline(cin, newRecord->doctorName);

    cout << "Nhap ngay kham (dd/mm/yyyy): ";
    getline(cin, newRecord->date);

    newRecord->next = medicalRecordList;
    medicalRecordList = newRecord;

    saveMedicalRecordsToFile(medicalRecordList, "medical_records.txt");

    cout << "Phieu kham da duoc them thanh cong.\n";
}

struct Disease {
    string name;
    string description;
    Disease* next;
};

Disease* diseaseList = NULL;

void saveDiseasesToFile(Disease* diseaseList, const string& filename) {
    ofstream file(filename.c_str(), ios::trunc);
    if (!file) {
        cout << "Khong the mo file de ghi danh sach benh.\n";
        return;
    }

    Disease* current = diseaseList;
    while (current != NULL) {
        file << current->name << endl;
        file << current->description << endl;
        current = current->next;
    }

    file.close();
}
void loadDiseasesFromFile(Disease*& diseaseList, const string& filename) {
    ifstream file(filename.c_str());
    if (!file) {
        cout << "Khong the mo file de doc danh sach benh.\n";
        return;
    }

    while (!file.eof()) {
        Disease* newDisease = new Disease;
        getline(file, newDisease->name);
        getline(file, newDisease->description);

        if (newDisease->name.empty()) {
            delete newDisease;
            break;
        }

        newDisease->next = diseaseList;
        diseaseList = newDisease;
    }

    file.close();
}
void addDisease() {
    Disease* newDisease = new Disease;

    cout << "Nhap ten benh: ";
    cin.ignore();
    getline(cin, newDisease->name);

    cout << "Nhap mo ta benh: ";
    getline(cin, newDisease->description);

    newDisease->next = diseaseList;
    diseaseList = newDisease;

    saveDiseasesToFile(diseaseList, "diseases.txt");

    cout << "Benh da duoc them thanh cong.\n";
}
void printDiseases() {
    if (diseaseList == NULL) {
        cout << "Danh sach benh rong.\n";
        return;
    }

    Disease* current = diseaseList;
    int index = 1;
    while (current != NULL) {
        cout << "Benh " << index << ":\n";
        cout << "Ten: " << current->name << endl;
        cout << "Mo ta: " << current->description << endl;
        cout << "-----------------------------\n";
        current = current->next;
        index++;
    }
}


bool isValidNumber(int& num) {
    if (cin >> num) {
        return true;
    } else {
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  
        return false;
    }
}



void mainMenu(Patient*& patientList) {
    int choice;
    do {
        system("cls"); 
        cout << "=============================================\n";
        cout << "        CHUONG TRINH QUAN LY PHONG KHAM      \n";
        cout << "           Nhom N49 - De 09                  \n";
        cout << "       Thanh vien: Hoanh - Huan - Khuong      \n";
        cout << "=============================================\n";
        cout << "1. Quan ly Benh nhan\n";
        cout << "2. Phieu kham Benh\n";
        cout << "3. Danh muc Benh\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "---------------------------------------------\n";
        cout << "Chon muc (0-3): ";
        cin >> choice;

        switch (choice) {
            case 1:
            	patientMenu(patientList);
                break;
            case 2:
                medicalRecordMenu();
                break;
            case 3:
                diseaseMenu();
                break;
            case 0:
                cout << "Dang thoat chuong trinh...\n";
                break;
            default:
                cout << "Lua chon khong hop le. Vui long nhap lai.\n";
                system("pause");
                break;
        }
    } while (choice != 0);
}

void patientMenu(Patient*& patientList) {
	system("cls"); 
    int choice;
    do {
        cout << "=====================================\n";
        cout << "        QUAN LY BENH NHAN           \n";
        cout << "=====================================\n";
        cout << "1. In danh sach benh nhan\n";
        cout << "2. Them benh nhan\n";
        cout << "3. Sua benh nhan\n";
        cout << "4. Xoa benh nhan\n";
        cout << "5. Tim kiem benh nhan\n";
        cout << "6. Sap xep benh nhan \n";
        cout << "7. Tim nhanh du lieu benh nhan\n";
        cout << "8. Tong so benh nhan, so tuoi trung binh\n";
        cout << "9. Thong ke benh nhan theo nhom tuoi\n";
        cout << "10. Lam moi\n";
        cout << "0. Quay lai\n";
        cout << "-------------------------------------\n";
        cout << "Chon muc (0-11): ";
        cin >> choice;

        switch (choice) {
            case 1:
                printPatients(patientList);  
                break;
            case 2:
               {
			    int id, age;
			    string name, gender, disease;
			
			    cout << "Nhap ID benh nhan: ";
			    while (!isValidNumber(id)) {  
			        cout << "ID khong hop le. Vui long nhap lai: ";
			    }
			    cin.ignore(numeric_limits<streamsize>::max(), '\n');  
			
			    cout << "Nhap ten benh nhan: ";
			    getline(cin, name);
			
			    cout << "Nhap tuoi benh nhan: ";
			    while (!isValidNumber(age) || age <= 0) {  
			        cout << "Tuoi khong hop le. Vui long nhap lai:  ";
			    }
			    cin.ignore(numeric_limits<streamsize>::max(), '\n');  
			
			    cout << "Nhap gioi tinh benh nhan: ";
			    getline(cin, gender);
			
			    cout << "Nhap benh ly: ";
			    getline(cin, disease);
			
			    addPatient(patientList, id, name, age, gender, disease);
			    savePatientsToFile(patientList, "patients.txt");
			
			    break;
			    }
            case 3:
                editPatient(patientList);  
                savePatientsToFile(patientList, "patients.txt");
                break;
            case 4:
                deletePatient(patientList);  
                 savePatientsToFile(patientList, "patients.txt");
                break;
            case 5:
            	findPatient(patientList);
            	break;
		    case 6:
                arrangePatient(patientList);
                break;
            case 7:
                queryPatient(patientList) ;
                break;
            case 8:
                calculatePatient(patientList);
                break;
            case 9:
                countPatientsByAgeGroup(patientList);
                break;
            case 10:
                system("cls"); 
                break;
            case 0:
                cout << "Quay lai menu chinh...\n";
                break;
            default:
                cout << "Lua chon khong hop le. Vui long nhap lai.\n";
                system("pause");
                break;
        }
    } while (choice != 0);
}
void medicalRecordMenu() {
	system("cls"); 
    int choice;
    do {
        cout << "=====================================\n";
        cout << "        PHIEU KHAM BENH             \n";
        cout << "=====================================\n";
        cout << "1. In danh sach phieu kham\n";
        cout << "2. Them phieu kham\n";
        cout << "3. Lam moi\n";
        cout << "0. Quay lai\n";
        cout << "-------------------------------------\n";
        cout << "Chon muc (0-2): ";
        cin >> choice;

        switch (choice) {
            case 1:
                printMedicalRecords();  
                break;
            case 2:
                addMedicalRecord();
                break;
            case 3:
                system("cls"); 
                break;
            case 0:
                cout << "Quay lai menu chinh...\n";
                break;
            default:
                cout << "Lua chon khong hop le. Vui long nhap lai.\n";
                system("pause");
                break;
        }
    } while (choice != 0);
}
void diseaseMenu() {
	system("cls"); 
    int choice;
    do {
        cout << "=====================================\n";
        cout << "        DANH MUC BENH               \n";
        cout << "=====================================\n";
        cout << "1. In danh sach benh\n";
        cout << "2. Them benh\n";
        cout << "3. Lam moi\n";
        cout << "0. Quay lai\n";
        cout << "-------------------------------------\n";
        cout << "Chon muc (0-2): ";
        cin >> choice;

        switch (choice) {
            case 1:
                printDiseases(); 
                break;
            case 2:
                addDisease();
                break;
            case 3:
                system("cls"); 
                break;
            case 0:
                cout << "Quay lai menu chinh...\n";
                break;
            default:
                cout << "Lua chon khong hop le. Vui long nhap lai.\n";
                system("pause");
                break;
        }
    } while (choice != 0);
}

void findPatient(Patient*& patientList) {
	system("cls"); 
    int choice;
    do {
        cout << "=====================================\n";
        cout << "        TIM BENH NHAN              \n";
        cout << "=====================================\n";
        cout << "1. Tim kiem benh nhan theo ID\n";
        cout << "2. Tim kiem benh nhan theo Ten\n";
        cout << "0. Quay lai\n";
        cout << "-------------------------------------\n";
        cout << "Chon muc (0-2): ";
        cin >> choice;

        switch (choice) {
            case 1: {
			    int id;
			    cout << "Nhap ID benh nhan can tim: ";
			    while (!isValidNumber(id)) {
			        cout << "ID khong hop le. Vui long nhap lai: ";
			    }
			
			    Patient* patient = searchPatientByID(patientList, id);
			    if (patient != NULL) {
			        cout << "Benh nhan tim thay la benh nhan: " << patient->name << endl;
			    } else {
			        cout << "Khong tim thay benh nhan!" << endl;
			    }
			    break;
			  }
            case 2:
            	{
            		string name;
			    cout << "Nhap ten benh nhan can tim: ";
			    cin.ignore(); // Xóa b? b? d?m n?u có
			    getline(cin, name); // Nh?p tên b?nh nhân
			    
			    Patient* patient = searchPatientByName(patientList, name);
			    if (patient != NULL) {
			        cout << "Benh nhan tim thay: " << patient->name << " - Tuoi: " << patient->age << endl;
			    } else {
			        cout << "Khong tim thay benh nhan!\n";
			    }
			    break;
				}
                
            case 0:
                cout << "Quay lai menu chinh...\n";
                break;
            default:
                cout << "Lua chon khong hop le. Vui long nhap lai.\n";
                system("pause");
                break;
        }
    } while (choice != 0);
}

void arrangePatient(Patient*& patientList) {
	system("cls"); 
    int choice;
    do {
        cout << "=====================================\n";
        cout << "        SAP XEP BENH NHAN              \n";
        cout << "=====================================\n";
        cout << "1. Sap xep benh nhan co tuoi tu thap den cao\n";
        cout << "2. Sap xep benh nhan co tuoi tu cao ve thap\n";
        cout << "3. Sap xep benh nhan theo ten tu a-z\n";
        cout << "4. Sap xep benh nhan theo ten tu z-a\n";
        cout << "0. Quay lai\n";
        cout << "-------------------------------------\n";
        cout << "Chon muc (0-2): ";
        cin >> choice;

        switch (choice) {
            case 1:
                sortPatientsByAgeAscending(patientList);
                cout << "Danh sach benh nhan da duoc sap xep theo tuoi tu thap den cao.\n";
                printPatients(patientList); 
                break;
            case 2:
                sortPatientsByAgeDescending(patientList);
                cout << "Danh sach benh nhan da duoc sap xep theo tuoi tu cao ve thap.\n";
                printPatients(patientList); 
                break;
            case 3:
		        sortPatientsByNameAscending(patientList);
		        printPatients(patientList); 
		        break;
		    case 4:
		        sortPatientsByNameDescending(patientList);
		        printPatients(patientList); 
		        break;
            case 0:
                cout << "Quay lai menu chinh...\n";
                break;
            default:
                cout << "Lua chon khong hop le. Vui long nhap lai.\n";
                system("pause");
                break;
        }
    } while (choice != 0);
}

void queryPatient(Patient*& patientList) {
	system("cls"); 
    int choice;
    do {
        cout << "=====================================\n";
        cout << "        SAP XEP BENH NHAN              \n";
        cout << "=====================================\n";
        cout << "1. Tim benh nhan co tuoi cao nhat\n";
        cout << "2. Tim benh nhan co tuoi thap nhat\n";
        cout << "3. Tim benh nhan gioi tinh Nam co tuoi cao nhat\n";
        cout << "4. Tim benh nhan gioi tinh Nu co tuoi cao nhat\n";
        cout << "0. Quay lai\n";
        cout << "-------------------------------------\n";
        cout << "Chon muc (0-2): ";
        cin >> choice;

        switch (choice) {
            case 1:
                findOldestPatient(patientList);  
                break;
            case 2:
                findYoungestPatient(patientList);  
                break;
            case 3:
		        findOldestMalePatient(patientList) ;
		        break;
		    case 4:
		        findOldestFemalePatient(patientList) ;
		        break;
            case 0:
                cout << "Quay lai menu chinh...\n";
                break;
            default:
                cout << "Lua chon khong hop le. Vui long nhap lai.\n";
                system("pause");
                break;
        }
    } while (choice != 0);
}
void calculatePatient(Patient*& patientList) {
	system("cls"); 
    int choice;
    do {
        cout << "=====================================\n";
        cout << "        SAP XEP BENH NHAN              \n";
        cout << "=====================================\n";
        cout << "1. Tong so benh nhan, so tuoi trung binh\n";
        cout << "2. Tong so benh nhan gioi tinh Nam\n";
        cout << "3. Tong so benh nhan gioi tinh Nu\n";
        cout << "4. So tuoi trung binh cua benh nhan Nam\n";
        cout << "5. So tuoi trung binh cua benh nhan Nu\n";
        cout << "0. Quay lai\n";
        cout << "-------------------------------------\n";
        cout << "Chon muc (0-2): ";
        cin >> choice;

        switch (choice) {
            case 1:
                countPatientsAndAverageAge(patientList); 
                break;
             case 2:
                countMalePatients(patientList);
                break;
            case 3:
                countFemalePatients(patientList);
                break;
            case 4:
                averageAgeMale(patientList);
                break;
            case 5:
                averageAgeFemale(patientList);
                break;
            case 0:
                cout << "Quay lai menu chinh...\n";
                break;
            default:
                cout << "Lua chon khong hop le. Vui long nhap lai.\n";
                system("pause");
                break;
        }
    } while (choice != 0);
}
int main() {
    Patient* patientList = NULL;
    

    loadPatientsFromFile(patientList, "patients.txt");
    loadMedicalRecordsFromFile(medicalRecordList, "medical_records.txt");
    loadDiseasesFromFile(diseaseList, "diseases.txt");

    mainMenu(patientList);

    return 0;
}

