//Create a Product class with :

	//Private members :
		//productID(string)
		//productName(string)
		//quantity(int)
		//price(double)

	//Public methods :
	//setProductData() – input details
	//displayProduct() – print product info
	//updateQuantity(int change) – adjust stock
	//getProductID() – return productID for searching

//In  the main() :

//	Use vector<Product> to store products.

	//Show a menu with options :

//Add new product
//Display all products
//Search product by ID
//Update stock(add or remove quantity)
//Save all data to a file
//Load data from file
//Exit

//Use ofstream and ifstream for file handling.

//Bonus features :
//Sort products by name or price.
//Prevent negative stock.
//Format output with iomanip for cleaner tables.

#include<iostream>
#include<vector>	
#include<fstream>
#include<iomanip>
#include<string>
#include<algorithm>
#include<limits>
#include<numeric>
using namespace std;

class product {
private:
	string productid;
	string productname;
	int quantity;
	double price;
public:
	//setProductData() – input details
//displayProduct() – print product info
//updateQuantity(int change) – adjust stock
//getProductID() – return productID for searching
	void setProductData() {

		cout << "Enter Product ID: ";
		cin >> productid;

		cout << "enter Product Name: ";
		cin.ignore();
		getline(cin, productname);

		cout << "Enter product price: ";
		cin >> price;

		cout << "Enter product Quantity: ";
		cin >> quantity;

	}
	void displayProduct() {
		cout << productid << "          ";
		cout << productname << "            ";
		cout << quantity << "      ";
		cout << "$" << price << "        ";
		cout << "$" << price * quantity << endl;




	}
	void updateQuantity(int change)
	{
		if (quantity+ change< 0){
			cout << "Error: Invalid Input" << endl;
		}
		else {
			quantity += change;
			cout << "Updated Successful" << endl;
		}

	}

	//for the saving of user inputs
	string toFilestring()const {

		return productid + "|" + productname + "|" + to_string(quantity) + "|" + to_string(price);

	}

		
	void fromfilestring(const string& line) {
		size_t pos1 = line.find('|');
		size_t pos2 = line.find('|', pos1 + 1);
		size_t pos3 = line.find('|', pos2 + 1);

		productid = line.substr(0, pos1);
		productname = line.substr( pos1 + 1, pos2 - pos1 - 1);
		quantity = stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
		price = stoi(line.substr(pos3 + 1));




	}
	string getproductID()
	{
		return productid;
			
	}
};


void savetofile(const vector<product>& products) {

	ofstream file("Products.txt");
	for (auto& p : products) {
		file << p.toFilestring() << endl;
	}
	cout << "File has being Saved Sucessfully" << endl;
}

void loadfromfile(vector<product>& products) {


	ifstream file("products.txt");
	string line;
	products.clear();
	while (getline(file, line)) {
		product p;
		p.fromfilestring(line);
		products.push_back(p);
	}
	cout << "file loaded form file!" << endl;

}

int main()
{
	int choice;
	vector<product>goods;
	do
	{
		cout << "Shopping Menu" << endl;
		cout << "1. Add product\n";
		cout << "2. Display all Products\n";
		cout << "3. Search a Product ID\n";
		cout << "4. Updating Stock (add or remove quantity)\n";
		cout << "5. Save all data to file\n";
		cout << "6. Load Data from file\n";
		cout << "7. Exit\n";
		cin >> choice;

		if (choice == 1) {
			product p;
			p.setProductData();
			goods.push_back(p);

		}
		else if (choice == 2) {
			cout << left << setw(15) << "Product ID"
				<< setw(20) << "Name"
				<< setw(10) << "Quantity"
				<< setw(10) << "Price"
				<< setw(12) << "Total" << endl;
			cout << string(65, '-') << endl;
			for (auto& p : goods) {
				p.displayProduct();
			}

		}
		else if (choice == 3) {
			string id;
			cout << "Search id: ";
			cin >> id;
			bool found = false;
			for (auto& p : goods) {
		if(p.getproductID() == id) {
			p.displayProduct();
			found == true;
			break;
				}
				
			}
			if (!found) cout << "Product not found!" << endl;
		}
		else if (choice == 4) {

			string id;
			int change;
			cout << "Enter Product id to change: ";
			cin >> id;
			cout << "Enter Quality to be added(negative to remove): ";
			cin >> change;
			bool found = false;
			for (auto& p : goods) {
				if (p.getproductID() == id) {
					p.displayProduct();
					p.updateQuantity(change);
					found = true;
					break;

				}

			}

			if (!found) cout << "Product not found!";

		}
		else if (choice == 5) {

			savetofile(goods);

		}
		else if (choice == 6) {
			loadfromfile(goods);


		}







	} while (choice != 7);



		return 0;
}



