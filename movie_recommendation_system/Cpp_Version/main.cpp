#include <iostream>
#include "recommender.hpp"
#include <fstream>
#include <vector>
#include <sstream>

using namespace std;

// Function to read a CSV file
vector<vector<string>> readCSV(const string& filename) {
    vector<vector<string>> data;
    ifstream file(filename);
    string line;

    while (getline(file, line)) {
        vector<string> row;
        stringstream lineStream(line);
        string cell;

        while (getline(lineStream, cell, ',')) {
            row.push_back(cell);
        }
        data.push_back(row);
    }
    return data;
}


using namespace std;

// Usage: recommender [csv_path] [movie_title]
// Defaults: data/movies.csv and "Toy Story (1995)".
int main(int argc, char* argv[]) {
	string csvPath = argc > 1 ? argv[1] : "data/movies.csv";
	string movie = argc > 2 ? argv[2] : "Toy Story (1995)";

	ifstream check(csvPath);
	if (!check) {
		cerr << "Cannot open CSV file: " << csvPath << endl;
		return 1;
	}
	check.close();

	Recommender recommender(csvPath);
	vector<string> recommendations = recommender.getRecommendations(movie, 10);

	cout << "Recommendations for " << movie << " : " << endl;
	for (const auto& rec : recommendations) {
		cout << " - " << rec << endl;
	}
	return 0;
}
