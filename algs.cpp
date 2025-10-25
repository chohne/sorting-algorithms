#pragma once

#include <vector>;
#include <set>;
using namespace std;

// Sorts the given vector by subdividing it into two sections that are greater/lesser than the selected pivot
static void quick_sort(vector<int> &numbers, bool first = true) {
	int pivot = numbers.back();

	// Split the vector into two sections based on if the value is greater or less than the pivot
	vector<int> lesser, greater = {};
	for (int index = 0; index < numbers.size(); index++) {
		if (numbers[index] < pivot) {
			lesser.push_back(numbers[index]);
		}
		else if (numbers[index] > pivot) {
			greater.push_back(numbers[index]);
		}
	}

	// Sort each sub-vector if they still contain elements
	if (lesser.size() > 1) {
		quick_sort(lesser, false);
	}
	if (greater.size() > 1) {
		quick_sort(greater, false);
	}

	// Don't combine the vectors on every call to the function
	if (not first) {
		return;
	}

	// Combine the vectors together with the use of a temporary multiset
	multiset<int> numberSet(lesser.begin(), lesser.end());
	numberSet.insert(pivot);
	numberSet.insert(greater.begin(), greater.end());

	// Convert the multiset back into the original vector
	numbers = vector<int>(numberSet.begin(), numberSet.end());
}

// Sorts the given vector by performing insertion sorts on sub-lists of every nth element
static void shell_sort(vector<int> &numbers) {

	// Repeat several times, decreasing the interval every iteration
	for (int interval = numbers.size() / 100; interval > 0; interval--) {

		// Check every nth element where n is the current interval
		for (int index = 0; index < numbers.size(); index += interval) {
			int value = numbers.at(index);

			// Push the value back through the vector until it is sorted in the correct spot
			int newIndex = index - interval;
			while (newIndex >= 0 && numbers.at(newIndex) > value) {
				numbers.at(newIndex + interval) = numbers.at(newIndex);
				newIndex -= interval;
			}

			// Assign the value to the new index in the vector
			numbers.at(newIndex + interval) = value;
		}
	}
}

// Sorts the given vector by splitting it into small sections and sorting them while merging back into the original vector
static void merge_sort(vector<int>& numbers) {
	int size = numbers.size();

	// The vector has a size of one and is already 'sorted'
	if (size <= 1) {
		return;
	}

	// Split the vector into two sections
	vector<int> firstHalf = vector<int>(numbers.begin(), numbers.begin() + size / 2);
	vector<int> secondHalf = vector<int>(numbers.begin() + size / 2, numbers.end());

	// Sort the sections first
	merge_sort(firstHalf);
	merge_sort(secondHalf);

	// Merge the values into the original vector by comparing them
	int index = 0, indexFirst = 0, indexSecond = 0;
	while (indexFirst < firstHalf.size() && indexSecond < secondHalf.size()) {
		if (firstHalf.at(indexFirst) <= secondHalf.at(indexSecond)) {
			numbers.at(index) = firstHalf.at(indexFirst);
			indexFirst++;
		}
		else {
			numbers.at(index) = secondHalf.at(indexSecond);
			indexSecond++;
		}
		index++;
	}
	
	// Finish merging any leftover values in the vectors
	if (indexFirst < firstHalf.size()) {
		copy(firstHalf.begin() + indexFirst, firstHalf.end(), numbers.begin() + index);
	}
	if (indexSecond < secondHalf.size()) {
		copy(secondHalf.begin() + indexSecond, secondHalf.end(), numbers.begin() + index);
	}
}