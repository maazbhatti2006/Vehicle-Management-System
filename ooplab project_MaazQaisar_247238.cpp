#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Vehicle {
protected:
    string brand;
    string model;
    float price;
public:
    Vehicle() {
        brand = "";
        model = "";
        price = 0.0;
    }
    virtual void input() {
        cout << "Enter Vehicle Brand: ";
        getline(cin,brand);
        cout << "Enter Vehicle Model: ";
        getline(cin,model);
        cout << "Enter Vehicle Price: ";
        cin >> price;
        cin.ignore(); // Ignore the newline character left in the buffer
    }
    virtual void display() = 0;  

    virtual void saveToFile(ofstream &out) {
        out << brand << " " << model << " " << price;
    }
    string getbrand() {
    return brand;
}

    virtual ~Vehicle() {}
};

class Car : public Vehicle {
    int numDoors;
    string fuelType;
public:
    Car() : Vehicle() {
        numDoors = 0;
        fuelType = "";
    }
    void input() override {
        Vehicle::input();
        cout << "Enter Number of Doors: ";
        cin >> numDoors;
        cout << "Enter Fuel Type: ";
        cin.ignore(); // Ignore the newline character left in the buffer
        getline(cin,fuelType);
    }
    void display() override {
        cout << "Car - Brand: " << brand << ", Model: " << model<< ", Price: " << price << ", Doors: " << numDoors 
        << ", Fuel Type: " << fuelType << endl;
    }
    void saveToFile(ofstream &out) override {
        Vehicle::saveToFile(out);
        out << numDoors << " " << fuelType << endl;
    }
};

class Truck : public Vehicle {
    bool isLoaded;
    float mileage;
public:
    Truck() : Vehicle() {
        isLoaded = false;
        mileage = 0.0;
    }
    void input() override {
        Vehicle::input();
        cout << "\nIs the Truck Loaded? (1 for Yes / 0 for No): ";
        cin >> isLoaded;
        cout << "\nEnter Truck Mileage (km/l): ";
        cin >> mileage;
    }
    void display() override {
        cout << "Truck - Brand: " << brand << ", Model: " << model<< ", Price: " << price << ", Loaded: " << (isLoaded ? "Yes" : "No")
             << ", Mileage: " << mileage << " km/l" << endl;
    }
    void saveToFile(ofstream &out) override {
        Vehicle::saveToFile(out);
        out << isLoaded << " " << mileage << endl;
    }
};

void readFromFile() {
    ifstream inFile("vehicle_data.txt");
    if(inFile.is_open()) {
        cout << "\n--- Reading Data from File ---\n";
        string brand, model, fuelType;
        float price, mileage;
        int numDoors;
        bool isLoaded;

        inFile >> brand >> model >> price >> numDoors >> fuelType;
        cout << "Car Data: Brand: " << brand << ", Model: " << model << ", Price: " << price << ", Doors: " << numDoors 
             << ", Fuel Type: " << fuelType << endl;

        inFile >> brand >> model >> price >> isLoaded >> mileage;
        cout << "Truck Data: Brand: " << brand << ", Model: " << model 
             << ", Price: " << price << ", Loaded: " << (isLoaded ? "Yes" : "No") << ", Mileage: " << mileage << " km/l" << endl;

        inFile.close();
    } else {
        cout << "Error" << endl;
    }
}



int main(){
   Vehicle * vehicles[10];
int count =0;
int choice;
cout<<"enter choice:";

do{
cout<<"1.ADD CAR"<<endl;
cout<<"2.ADD TRUCK"<<endl;
cout<<"3.DISPLAY ALL"<<endl;
cout<<"4.SEARCH"<<endl;
cout<<"5.EXIT"<<endl;
cin>>choice;
if(choice==1){

if(count<10){
    vehicles[count]=new Car();
vehicles[count]->input();
count++;
}
    else{
        cout<<"ERR-STORAGE FULL"<<endl;
    }
    
}
 if(choice==2){
 if(count<10)
    {
     vehicles[count]=new Truck();
     vehicles[count]->input();
   count++;}
    else
    {cout<<"ERR-STORAGE FULL"<<endl;
    }}

 if(choice==3){
for(int i=0;i<count;i++)
vehicles[i]->display();
}

 if(choice==4){
string brand;
cout<<"enter brand:"<<endl;
cin.ignore();
getline(cin,brand);
for(int i=0;i<count;i++)
if(vehicles[i]->getbrand()==brand){
vehicles[i]->display();}
} 
}while(choice !=5);

    ofstream outFile("vehicle_data.txt");
    if(outFile.is_open()) {
       for(int i=0; i<count; i++){
        vehicles[i]->saveToFile(outFile);
       }
        cout << "\nData saved successfully!"<<endl;
    } else {
        cout << "Error" << endl;
    }
    outFile.close();

    for(int i=0;i<count;i++)
{
    delete vehicles[i];
}
return 0;
}
