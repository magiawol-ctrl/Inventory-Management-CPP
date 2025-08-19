#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

struct Item{
    string name;
    string id;
    string type;
    double price;
    int quantity;
};

void createRecord(fstream &io, Item &item){
    cout<<"Enter the product's name: ";
    cin.ignore();
    getline(cin,item.name);
    cout<<"Enter the product's ID: ";
    getline(cin,item.id);
    cout<<"Enter the product's price: ";
    cin>>item.price;
    cout<<"Enter the quantity of the product: ";
    cin>>item.quantity;
    cout<<"Enter the product's Type: ";
    cin.ignore();
    getline(cin,item.type);
    io.open("inventory.dat",ios::app | ios::out | ios::binary);
    if(io.is_open()){
        io.write(reinterpret_cast<char*>(&item), sizeof(Item));
        io.close();
    }
    else
        cout<<"Unable to create the file.\n";
}

void searchRecord(fstream &io, Item &item){
    int c;
    cout<<"Choose one of the following to optimize the search: "<<endl;
    cout<<"1. Name of the product"<<endl;
    cout<<"2. ID of the product"<<endl;
    cout<<"3. Type of the product"<<endl;
    cout<<"Your choice => ";
    cin>>c;
    if(c==1){
        string name;
        cout<<"Enter the name of the product you want to search for: ";
        cin.ignore();
        getline(cin,name);
        streampos pos;
        io.open("inventory.dat", ios::app | ios::in | ios::binary);
        if(io.is_open()){
            while(io.read(reinterpret_cast<char*>(&item), sizeof(Item))){
                if(item.name == name){
                    cout<<"Product found\n";
                    cout<<"Product name: "<<item.name<<endl;
                    cout<<"Product ID: "<<item.id<<endl;
                    cout<<"Product price: "<<item.price<<endl;
                    cout<<"Product's Type: "<<item.type<<endl; 
                    cout<<"Amount in stock: "<<item.quantity<<endl;
                }
                pos = io.tellg();
            }
            io.seekg(pos,ios::beg);
            io.close();
        }
        else
            cout<<"Unable to open the file.\n";
    }
    else if(c==2){
        string id;
        cout<<"Enter the ID of the product you want to search for: ";
        cin.ignore();
        getline(cin,id);
        streampos pos;
        io.open("inventory.dat", ios::app | ios::in | ios::binary);
        if(io.is_open()){
            while(io.read(reinterpret_cast<char*>(&item), sizeof(Item))){
                if(item.id == id){
                    cout<<"Product found\n";
                    cout<<"Product name: "<<item.name<<endl;
                    cout<<"Product ID: "<<item.id<<endl;
                    cout<<"Product price: "<<item.price<<endl;
                    cout<<"Product's Type: "<<item.type<<endl; 
                    cout<<"Amount in stock: "<<item.quantity<<endl;
                }
                pos = io.tellg();
            }
            io.seekg(pos,ios::beg);
            io.close();
        }
        else
            cout<<"Unable to open the file.\n";
    }
    else if(c==3){
        string type;
        cout<<"Enter the type of the product you want to search for: ";
        cin.ignore();
        getline(cin,type);
        streampos pos;
        io.open("inventory.dat", ios::app | ios::in | ios::binary);
        if(io.is_open()){
            while(io.read(reinterpret_cast<char*>(&item), sizeof(Item))){
                if(item.type == type){
                    cout<<"**********************************************************"<<endl;
                    cout<<"Product name: "<<item.name<<endl;
                    cout<<"Product ID: "<<item.id<<endl;
                    cout<<"Product price: "<<item.price<<endl;
                    cout<<"Product's Type: "<<item.type<<endl; 
                    cout<<"Amount in stock: "<<item.quantity<<endl;
                    
                }
                pos = io.tellg();
            }
            io.seekg(pos,ios::beg);
            io.close();
        }
        else
            cout<<"Unable to open the file.\n";
    }
}

void updateRecord(fstream &io, Item &updated) {
    int choice;
    cout<<"What do you want to update?"<<endl;
    cout<<"1. The whole information of the product"<<endl;
    cout<<"2. Name of the product"<<endl;
    cout<<"3. ID of the product"<<endl;
    cout<<"4. Price of the product"<<endl;
    cout<<"5. Type of the product"<<endl;
    cout<<"6. Quantity of the product in stock"<<endl;
    cout<<"Your choice => ";
    cin>>choice;
    io.open("inventory.dat", ios::in | ios::out | ios::binary);
    if (io.is_open()){ 
        if(choice == 1){
            string pname;
            string newid, newtype, newname;
            int newquantity;
            double newprice;
            cout << "Enter the name of the product you want to update: ";
            cin.ignore();
            getline(cin, pname);
        
       
        // Read the file and update the item if found
            bool found = false;
            io.seekg(0, ios::beg); // Move to the beginning of the file
            while (io.read(reinterpret_cast<char*>(&updated), sizeof(Item)) && !found) {
                if (updated.name == pname) {
                    // Prompt the user for new values
                    cout << "Enter the new name: ";
                    getline(cin, newname);
                    cout << "Enter the new ID: ";
                    getline(cin, newid);
                    cout << "Enter the Type: ";
                    getline(cin, newtype);
                    cout << "Enter the updated price: ";
                    cin >> newprice;
                    cout << "Enter the new quantity: ";
                    cin >> newquantity;

                    // Assign the new values to the item
                    updated.name = newname;
                    updated.id = newid;
                    updated.price = newprice;
                    updated.type = newtype;
                    updated.quantity = newquantity;

                    // Move the file pointer to the beginning of the current record
                    io.seekp(-static_cast<int>(sizeof(Item)), ios::cur);

                    // Write the updated item back to the file
                    io.write(reinterpret_cast<char*>(&updated), sizeof(Item));

                    found = true;
            }
            }
            io.close();
            if (!found) 
            cout << "Product not found.\n";  
    
    }
    else if(choice == 2){
        string pname , newname;
        cout << "Enter the name of the product you want to update: ";
        cin.ignore();
        getline(cin, pname);
        // Read the file and update the item if found
            bool found = false;
            io.seekg(0, ios::beg); // Move to the beginning of the file
            while (io.read(reinterpret_cast<char*>(&updated), sizeof(Item)) && !found) {
                if (updated.name == pname) {
                    // Prompt the user for new values
                    cout << "Enter the new name: ";
                    getline(cin, newname);
                    // Assign the new values to the item
                    updated.name = newname;

                    // Move the file pointer to the beginning of the current record
                    io.seekp(-static_cast<int>(sizeof(Item)), ios::cur);

                    // Write the updated item back to the file
                    io.write(reinterpret_cast<char*>(&updated), sizeof(Item));

                    found = true;
            }
            }
            io.close();
            if (!found) 
            cout << "Product not found.\n";
    }
    else if(choice == 3){
        string pname , newid;
        cout << "Enter the name of the product you want to update: ";
        cin.ignore();
        getline(cin, pname);
        // Read the file and update the item if found
            bool found = false;
            io.seekg(0, ios::beg); // Move to the beginning of the file
            while (io.read(reinterpret_cast<char*>(&updated), sizeof(Item)) && !found) {
                if (updated.name == pname) {
                    // Prompt the user for new values
                    cout << "Enter the new ID: ";
                    getline(cin, newid);
                    // Assign the new values to the item
                    updated.id = newid;

                    // Move the file pointer to the beginning of the current record
                    io.seekp(-static_cast<int>(sizeof(Item)), ios::cur);

                    // Write the updated item back to the file
                    io.write(reinterpret_cast<char*>(&updated), sizeof(Item));

                    found = true;
            }
            }
            io.close();
            if (!found) 
            cout << "Product not found.\n";
    }
    else if(choice == 4){
        string pname;
        double newprice;
        cout << "Enter the name of the product you want to update: ";
        cin.ignore();
        getline(cin, pname);
        // Read the file and update the item if found
            bool found = false;
            io.seekg(0, ios::beg); // Move to the beginning of the file
            while (io.read(reinterpret_cast<char*>(&updated), sizeof(Item)) && !found) {
                if (updated.name == pname) {
                    // Prompt the user for new values
                    cout << "Enter the new price: ";
                    cin>>newprice;
                    // Assign the new values to the item
                    updated.price = newprice;

                    // Move the file pointer to the beginning of the current record
                    io.seekp(-static_cast<int>(sizeof(Item)), ios::cur);

                    // Write the updated item back to the file
                    io.write(reinterpret_cast<char*>(&updated), sizeof(Item));

                    found = true;
            }
            }
            io.close();
            if (!found) 
            cout << "Product not found.\n";
    }
    else if(choice == 5){
        string pname , newtype;
        cout << "Enter the name of the product you want to update: ";
        cin.ignore();
        getline(cin, pname);
        // Read the file and update the item if found
            bool found = false;
            io.seekg(0, ios::beg); // Move to the beginning of the file
            while (io.read(reinterpret_cast<char*>(&updated), sizeof(Item)) && !found) {
                if (updated.name == pname) {
                    // Prompt the user for new values
                    cout << "Enter the updated type: ";
                    getline(cin, newtype);
                    // Assign the new values to the item
                    updated.type = newtype;

                    // Move the file pointer to the beginning of the current record
                    io.seekp(-static_cast<int>(sizeof(Item)), ios::cur);

                    // Write the updated item back to the file
                    io.write(reinterpret_cast<char*>(&updated), sizeof(Item));

                    found = true;
            }
            }
            io.close();
            if (!found) 
            cout << "Product not found.\n";
    }
    else if(choice == 6){
        string pname; 
        int quantity;
        cout << "Enter the name of the product you want to update: ";
        cin.ignore();
        getline(cin, pname);
        io.open("inventory.dat", ios::in | ios::out | ios::binary);
        // Read the file and update the item if found
            bool found = false;
            io.seekg(0, ios::beg); // Move to the beginning of the file
            while (io.read(reinterpret_cast<char*>(&updated), sizeof(Item)) && !found) {
                if (updated.name == pname) {
                    // Prompt the user for new values
                    cout << "Enter the new price: ";
                    cin>>quantity;
                    // Assign the new values to the item
                    updated.quantity = quantity;

                    // Move the file pointer to the beginning of the current record
                    io.seekp(-static_cast<int>(sizeof(Item)), ios::cur);

                    // Write the updated item back to the file
                    io.write(reinterpret_cast<char*>(&updated), sizeof(Item));

                    found = true;
            }
            }
            io.close();
            if (!found) 
            cout << "Product not found.\n";
    }
    else
        cout<<"Invalid choice.\n";
    }
}

void deleteRecord(fstream &io, Item &item){
    fstream temp;
    string dname;
    cout<<"Enter the name of the product you want to delete: ";
    cin.ignore();
    getline(cin,dname);
    io.open("inventory.dat", ios::in | ios::out | ios::binary);
    if (io.is_open()){
        temp.open("temp.dat", ios::out | ios::binary);
        io.seekg(0, ios::beg); // Move to the beginning of the file
        while (io.read(reinterpret_cast<char*>(&item), sizeof(Item))){
            if(dname != item.name)
                temp.write(reinterpret_cast<char*>(&item), sizeof(Item));
        }
        temp.close();
        io.close();
        remove("inventory.dat");
        rename("temp.dat", "inventory.dat");
    }
    else 
        cout<<"Unable to open file./n";
}

void displayRecord(fstream &io, Item &item){
    io.open("inventory.dat", ios::in | ios::binary);
    if(io.is_open()){
        cout<<"Product Name\t\t"<<"Product ID\t"<<"Price\t\t"<<"Product type\t\t"<<"Amount in stock"<<endl;
        while(io.read(reinterpret_cast<char*>(&item),sizeof(Item))){
            cout<<item.name<<"\t\t\t"<<item.id<<"\t\t"<<item.price<<"\t\t"<<item.type<<"\t\t"<<item.quantity<<endl;
        }
        io.close();
    }
    else 
        cout<<"Unable to open the file.\n";
}

int main(){
    fstream io;
    Item item;
    int choice;
    int log;
    long int admin;
    cout<<"Choose one of the following to log in: "<<endl;
    cout<<"1. User"<<endl;
    cout<<"2. Admin"<<endl;
    cout<<"Your choice => ";
    cin>>log;
    if (log == 1){
        cout<<"Choose one of the following operations: "<<endl;
        cout<<"1. Search a product"<<endl;
        cout<<"2. View all products"<<endl;
        cout<<"3. Exit"<<endl;
        cout<<"Your choice => ";
        cin>>choice;
        if (choice == 1){
            searchRecord(io,item);
        }
        else if (choice == 2){
            displayRecord(io,item);
        }
        else if (choice ==3){
            exit;
        }
        else
            cout<<"Invalid choice.\n";
    }
    else if (log == 2){
        cout<<"Enter your password: ";
        cin>>admin;
        if(admin == 12345){
        cout<<"Choose one of the following operations: "<<endl;
        cout<<"1. Create / Add a product"<<endl;
        cout<<"2. Search a product"<<endl;
        cout<<"3. Update a product"<<endl;
        cout<<"4. Delete a product"<<endl;
        cout<<"5. View all products"<<endl;
        cout<<"6. Exit"<<endl;
        cout<<"Your choice => ";
        cin>>choice;

        if (choice == 1)
            createRecord(io , item);
        else if (choice == 2)
            searchRecord(io,item);
    
        else if (choice == 3)
            updateRecord(io,item);
    
        else if (choice == 4)
            deleteRecord(io,item);
    
        else if (choice == 5)
            displayRecord(io,item);
        else if (choice == 6)
            exit;
        else
            cout<<"Invalid choice.\n";
        }
        else 
            cout<<"Incorrect password. Please try again.\n";
    }

    return 0;
}
