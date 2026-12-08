#include <iostream>
#include <limits>
using namespace std;

// int main()
// {
//     cout << numeric_limits<int>::max();
// }
int getvalidnumber(string message ){
int number;
cout << message;
cin >> number; 
if (cin.fail()) {
    cin.clear(); // clear the error flag
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
    cout << "Invalid input. Please enter a valid number." << endl;
    return getvalidnumber(message); // recursively call the function again
}
else {
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard any remaining input
    return number;
};

}



int main (){
    string message[8]={
    
    "Enter a number for north vehicle lane 1: ",
    "Enter a number for north vehicle lane 2: ",
    "Enter a number for south vehicle lane 1: ",
    "Enter a number for south vehicle lane 2: ",
    "Enter a number for east vehicle lane 1: ",
    "Enter a number for east vehicle lane 2: ",
    "Enter a number for west vehicle lane 1: ",
    "Enter a number for west vehicle lane 2: "
};

    int newTraffic[8];

    for (int i =0; i< 8; i++){
        newTraffic[i] = getvalidnumber(message[i]);
    }

   
    cout << "The new traffic numbers are: "<< endl;
    for (int i = 0; i < 8; i++) {
        cout <<  newTraffic[i]<< ",";
    }
    cout << endl;
     return 0;
}
