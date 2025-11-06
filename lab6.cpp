#include <iostream>
#include <fstream>

using namespace std;

int main() {
  ifstream inputFile("text.txt");
  if (!inputFile.is_open()) {
    cout << "Error opening file!" << endl;
    return 1;
  }

  const int alphabetSize = 26;
  const char caseOffset = 'a' - 'A';
  
  int letterCount[alphabetSize] = {0};
  int pairCount[alphabetSize][alphabetSize] = {0};
  char previousChar = 0;
  char currentChar;

  while (inputFile.get(currentChar)) {
    // Приведение к нижнему регистру
    if (currentChar >= 'A' && currentChar <= 'Z') {
      currentChar = currentChar + caseOffset;
    }

    // Обработка только латинских букв
    if (currentChar >= 'a' && currentChar <= 'z') {
      int letterIndex = currentChar - 'a';
      letterCount[letterIndex]++;

      // Подсчет пар букв
      if (previousChar >= 'a' && previousChar <= 'z') {
        int previousIndex = previousChar - 'a';
        pairCount[previousIndex][letterIndex]++;
      }

      previousChar = currentChar;
    } else {
      previousChar = 0;
    }
  }

  inputFile.close();

  cout << "Letter frequency:" << endl;
  
  // Объявление переменной цикла отдельно
  int letterIndex;
  letterIndex = 0;
  while (letterIndex < alphabetSize) {
    if (letterCount[letterIndex] > 0) {
      cout << (char)('a' + letterIndex) << " : " << letterCount[letterIndex] << endl;
    }
    letterIndex++;
  }

  cout << endl << "Two-letter combinations frequency:" << endl;
  
  // Объявление переменных циклов отдельно
  int firstLetterIndex;
  int secondLetterIndex;
  
  firstLetterIndex = 0;
  while (firstLetterIndex < alphabetSize) {
    secondLetterIndex = 0;
    while (secondLetterIndex < alphabetSize) {
      if (pairCount[firstLetterIndex][secondLetterIndex] > 0) {
        cout << (char)('a' + firstLetterIndex) 
             << (char)('a' + secondLetterIndex) << " : " 
             << pairCount[firstLetterIndex][secondLetterIndex] << endl;
      }
      secondLetterIndex++;
    }
    firstLetterIndex++;
  }

  return 0;
}