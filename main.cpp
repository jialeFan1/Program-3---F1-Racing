#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "functions.h"
#include <vector>

using namespace std;

//double winnerTotalTime (vector<vector<double>>& driverTimes,  vector<vector<double>>& driverTimes_I);

int main() {
    string FirstLine;
    string FirstLine2;

    vector<vector<string>> driversInfo;
    vector<vector<double>> driverTimes;
    vector<string> driversInfoRow;
    vector<double> driversTimeRow;

    vector<vector<string>> driversInfo_I;
    vector<vector<double>> driverTimes_I;
    vector<string> driversInfoRow_I;
    vector<double> driversTimeRow_I;

    unsigned int i;
    unsigned int j;
    unsigned int k;

    ifstream netherlands_file("../Netherlands.csv");
    ifstream Italy_file("../Italy.csv");

    if (!netherlands_file.is_open() || !Italy_file.is_open()) {
        cout << "File [Netherlands.txt] or [Italy.txt] failed to open." << endl << endl;
        return 0;
    } else {
        cout << "Reading in Files..." << endl;
        getline(netherlands_file, FirstLine);
        // help to skip the first line in Netherlands.txt. It stored in string Firstline.
        getline(Italy_file, FirstLine2);
        // help to skip the first line in Italy.txt. It stored in string Firstline2.

        string line;
        while (getline(netherlands_file, line)) {
            string Name_N, CarType_N, CarNum_N, time_N;

            stringstream ss(line);
            // read from the file Netherlands.txt.

            getline(ss, Name_N, ',');
            driversInfoRow.push_back(Name_N);
            // get the Person's Name with a while loop form file,
            // store the names in a 1 D string vector;

            getline(ss, CarType_N, ',');
            driversInfoRow.push_back(CarType_N);
            // get the car types with a while loop form file,
            // store the car types in a 1 D string vector;

            getline(ss, CarNum_N, ',');
            driversInfoRow.push_back(CarNum_N);
            // get the car number with a while loop form file,
            // store the car number in a 1 D string vector;

            //Now the 1D vector contains 3 elements which are {PersonName, Cartype, CarNum};

            getline(ss, time_N, ',');
            driversTimeRow.push_back(stod(time_N));
            // change time (string variable) to double variable then store it in a double vector.

            driversInfo.push_back(driversInfoRow);
            //store the 1D string vector {PersonName, Cartype, CarNum} into the 2D vector.
            driverTimes.push_back(driversTimeRow);
            //store the 1D double vector into the 2D vector.
            driversInfoRow.clear();
            // clear the 1D vector for next loop;
            driversTimeRow.clear();
            // clear the 1D vector for next loop;
        }

        /*for (i = 0; i < driversInfo.size(); ++i){
            for (int j = 0; j < 3; ++j ){
                cout << driversInfo.at(i).at(j) << " ";
            }
            cout << endl;
        }

        for (i = 0; i < driversInfo.size(); ++i){
            for (int j = 0; j < 1; ++j ){
                cout << driverTimes.at(i).at(j);
            }
            cout << endl;
        }*/  // check the 2D vector table


        while (getline(Italy_file, line)) {
            string Name_I, CarType_I, CarNum_I, time_I;
            stringstream ss(line);

            getline(ss, Name_I, ',');
            driversInfoRow_I.push_back(Name_I);

            getline(ss, CarType_I, ',');
            driversInfoRow_I.push_back(CarType_I);

            getline(ss, CarNum_I, ',');
            driversInfoRow_I.push_back(CarNum_I);

            getline(ss, time_I, ',');
            driversTimeRow_I.push_back(stod(time_I));

            driversInfo_I.push_back(driversInfoRow_I);
            driverTimes_I.push_back(driversTimeRow_I);

            driversInfoRow_I.clear();
            driversTimeRow_I.clear();
            // cout << Name_I << " " << CarType_I << " " << CarNum_I << " "<< time_I <<endl;
        }

        /* for (i = 0; i < driversInfo_I.size(); ++i){
           for (int j = 0; j < 3; ++j ){
               cout << i << " || "<< j<< " || ";
               cout << driversInfo_I.at(i).at(j) << " ";

           }
           cout << endl;
       }

       for (i = 0; i < driversInfo_I.size(); ++i){
           for (int j = 0; j < 1; ++j ){
               cout << i << " || " << j<< " || ";
               cout << driverTimes_I.at(i).at(j);
           }
           cout << endl;
       }*/ // check the 2D vector table

        cout << "Calculating Times..." << endl;


        double WinnerTime_N = driverTimes.at(0).at(0);
        int temp;
        for (i = 0; i < driversInfo.size(); ++i) {
            if (driverTimes.at(i).at(0) < WinnerTime_N) {
                WinnerTime_N = driverTimes.at(i).at(0);
                temp = i;
            } // for Netherland
        }// find min for the 2D double vector driverTimes. Temp is the num of row it at in the 2D element.


        double WinnerTime_I = driverTimes_I.at(0).at(0);
        int temp2;
        for (j = 0; j < driversInfo_I.size(); ++j) {
            if (driverTimes_I.at(j).at(0) < WinnerTime_I) {
                WinnerTime_I = driverTimes_I.at(j).at(0);
                temp2 = j;
            } // for Italy
        }// find min for the 2D double vector driverTimes. Temp2 is the num of row it at in the 2D element.


        double TotalWinnerTime = driverTimes_I.at(0).at(0) + driverTimes.at(0).at(0);
        double temp3;
        int temp4;
        for (k = 0; k < driversInfo_I.size(); ++k) {
            temp3 = driverTimes_I.at(k).at(0) + driverTimes.at(k).at(0);
            if (temp3 < TotalWinnerTime) {
                TotalWinnerTime = temp3;
                temp4 = k;
            } // for total time
        } // add time Netherland to time Italy in each row of these two 2D vectors, then find min; temp4 is the row number of min time.

        cout << endl;
        cout << "Announcing the Winners!" << endl;
        cout << "Netherlands:    " << driversInfo.at(temp).at(0) << " with a time of " << WinnerTime_N << " minutes";
        cout << endl;
        cout << "Italy:          " << driversInfo_I.at(temp2).at(0) << " with a time of " << WinnerTime_I << " minutes";
        cout << endl;
        cout << "Total:          " << driversInfo_I.at(temp4).at(0) << " with a time of " << TotalWinnerTime
             << " minutes";
    }

    ofstream results_file;
    results_file.open ("../results.csv");
    if (!results_file.is_open()){
        cout << " File [results.txt] failed to open." <<endl;
    } else{
        results_file<< "Driver,Car,Car#,Netherlands,Italy,Total" << endl;
        // Write the first line into file;
        for (i = 0; i < driversInfo_I.size(); i++){
            // Write the number of lines that 2D Vector has for it's row num;
            results_file << driversInfo_I.at(i).at(0) << ","<< driversInfo_I.at(i).at(1)
            //              write in Person name (colum 0 )           write in car type (colum 1)
            << ","<< driversInfo_I.at(i).at(2) << "," << driverTimes.at(i).at(0) << ","
            //       write in Car num                           // write in time for Netherlands
            << driverTimes_I.at(i).at(0) << ","<< driverTimes_I.at(i).at(0) + driverTimes.at(i).at(0) << endl;
            // writr in time for Italy                      // writr in time for Netherlands
        }
    }

    results_file.close();
    netherlands_file.close();
    Italy_file.close();


    return 0;
}
