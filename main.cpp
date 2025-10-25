#include <iostream>;
#include <fstream>;

#include <random>;
#include <vector>;
using namespace std;

#include "algs.cpp";

int main() {

	const int ITERATIONS = 100;

	// Generate some numbers
	vector<int> numbers = {};
	for (int i = 0; i < 5000; i++) {
		numbers.push_back(10000 + (i * 7));
	}

	// Setup some vectors to store the calculation time of each sort
	vector<float> quick_time, shell_time, merge_time;
	
	// Run the quick sort algorithm
	for (int i = 0; i < ITERATIONS; i++) {

		// Shuffle the order of the numbers
		random_shuffle(numbers.begin(), numbers.end());

		// Verify that the numbers are properly shuffled
		/*for (int j = 0; j < 5000; j++) {
			cout << numbers[j] << endl;
		}*/

		clock_t time_elapsed = clock();
		quick_sort(numbers);
		time_elapsed = clock() - time_elapsed;
		quick_time.push_back((float)time_elapsed / CLOCKS_PER_SEC);

		// Check if the numbers are sorted
		/*for (int j = 0; j < 5000; j++) {
			cout << numbers[j] << endl;
		}*/
	}

	// Run the shell sort algorithm
	for (int i = 0; i < ITERATIONS; i++) {

		// Shuffle the order of the numbers
		random_shuffle(numbers.begin(), numbers.end());

		clock_t time_elapsed = clock();
		shell_sort(numbers);
		time_elapsed = clock() - time_elapsed;
		shell_time.push_back((float)time_elapsed / CLOCKS_PER_SEC);
	}
	
	// Run the merge sort algorithm
	for (int i = 0; i < ITERATIONS; i++) {

		// Shuffle the order of the numbers
		random_shuffle(numbers.begin(), numbers.end());

		clock_t time_elapsed = clock();
		merge_sort(numbers);
		time_elapsed = clock() - time_elapsed;
		merge_time.push_back((float)time_elapsed / CLOCKS_PER_SEC);
	}

	// Open a csv file to store data
	fstream dataFile("averagetimes.csv");
	dataFile << "Quick Sort,Shell Sort,Merge Sort" << endl;
	
	// Calculate total time
	float quick_avg = 0, shell_avg = 0, merge_avg = 0;
	for (int i = 0; i < ITERATIONS; i++) {
		quick_avg += quick_time.at(i);
		shell_avg += shell_time.at(i);
		merge_avg += merge_time.at(i);
		
		// Write to the data file
		dataFile << quick_time.at(i) << "," << shell_time.at(i) << "," << merge_time.at(i) << endl;
	}

	// Divide to get the average time
	quick_avg /= ITERATIONS;
	shell_avg /= ITERATIONS;
	merge_avg /= ITERATIONS;
	
	cout << "[Average Time (seconds)]" << endl;
	cout << "Quick Sort: " << quick_avg << endl;
	cout << "Shell Sort: " << shell_avg << endl;
	cout << "Merge Sort: " << merge_avg << endl;

	// Write average times to the bottom of the file
	dataFile << "Average Times:" << endl;
	dataFile << quick_avg << "," << shell_avg << "," << merge_avg << endl;
	dataFile.close();
}