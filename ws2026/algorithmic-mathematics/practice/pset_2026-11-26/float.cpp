#include <iomanip>
#include <iostream>
#include <vector>

// Calculates 2^exponent
double powerOfTwo(int exponent) {
  double result = 1.0;

  if (exponent >= 0) {
    for (int i = 0; i < exponent; i++) {
      result = result * 2.0;
    }
  } else {
    for (int i = 0; i < -exponent; i++) {
      result = result / 2.0;
    }
  }

  return result;
}

// Calculates one machine number
double calculateNumber(int sign, int exponent, int fractionBits) {
  double signValue = 1.0;

  if (sign == 1) {
    signValue = -1.0;
  }

  double mantissa = 1.0 + static_cast<double>(fractionBits) / 16.0;

  return signValue * mantissa * powerOfTwo(exponent);
}

// Generates all representable numbers
std::vector<double> generateNumbers() {
  std::vector<double> numbers(193, 0.0);

  int index = 0;

  // Add zero
  numbers[index] = 0.0;
  index++;

  // Generate positive and negative numbers
  for (int exponent = -2; exponent <= 3; exponent++) {
    for (int fractionBits = 0; fractionBits < 16; fractionBits++) {
      numbers[index] = calculateNumber(0, exponent, fractionBits);
      index++;

      numbers[index] = calculateNumber(1, exponent, fractionBits);
      index++;
    }
  }

  return numbers;
}

// Divides the vector into two parts
int partition(std::vector<double> &numbers, int low, int high) {
  double pivot = numbers[(low + high) / 2];

  int i = low;
  int j = high;

  while (i <= j) {
    while (numbers[i] < pivot) {
      i++;
    }

    while (numbers[j] > pivot) {
      j--;
    }

    if (i <= j) {
      double temporary = numbers[i];
      numbers[i] = numbers[j];
      numbers[j] = temporary;

      i++;
      j--;
    }
  }

  return i;
}

// Sorts the vector using Quick Sort
void quickSort(std::vector<double> &numbers, int low, int high) {
  if (low < high) {
    int index = partition(numbers, low, high);

    if (low < index - 1) {
      quickSort(numbers, low, index - 1);
    }

    if (index < high) {
      quickSort(numbers, index, high);
    }
  }
}

// Sorts all numbers
void sortNumbers(std::vector<double> &numbers) { quickSort(numbers, 0, 192); }

// Prints all numbers as decimal values
void printNumbers(const std::vector<double> &numbers) {
  std::cout << std::setprecision(10);

  for (int i = 0; i < 193; i++) {
    std::cout << numbers[i] << std::endl;
  }
}

int main() {
  std::vector<double> numbers = generateNumbers();

  sortNumbers(numbers);

  printNumbers(numbers);

  return 0;
}
