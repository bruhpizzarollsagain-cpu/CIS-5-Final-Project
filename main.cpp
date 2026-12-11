
// CIS 5 Final Project
// Programming Concepts and Methodology I
// Moreno Valley College, Fall 2026
// Student name: Mason Ayala

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>

struct Student {
    std::string name;
    double score;
};

void inputStudent(Student& student) {
    std::cout << "Enter student name: ";
    std::getline(std::cin, student.name);

    std::cout << "Enter student score: ";
    std::cin >> student.score;
    std::cin.ignore();
}

double calculateAverage(Student students[], int size) {
    double total = 0;

    for (int i = 0; i < size; i++) {
        total = total + students[i].score;
    }

    if (size > 0) {
        return total / size;
    }
    else {
        return 0;
    }
}

void printReport(Student students[], int size, double average) {
    Student* ptr = students;

    std::cout << "\nSTUDENT SCORE REPORT\n";

    std::cout << std::left
        << std::setw(20) << "Name"
        << std::setw(12) << "Score"
        << "Result\n";

    std::cout << "----------------------------------------\n";

    for (int i = 0; i < size; i++) {
        std::cout << std::left
            << std::setw(20) << ptr[i].name
            << std::setw(12) << std::fixed
            << std::setprecision(2) << ptr[i].score;

        if (ptr[i].score >= 70) {
            std::cout << "Passing\n";
        }
        else {
            std::cout << "Needs Improvement\n";
        }
    }

    std::cout << "----------------------------------------\n";
    std::cout << "Class Average: " << average << "\n";
}

void saveReport(Student students[], int size, double average) {
    std::ofstream outputFile("student_report.txt");

    if (outputFile.is_open()) {
        outputFile << "STUDENT SCORE REPORT\n";

        outputFile << std::left
            << std::setw(20) << "Name"
            << std::setw(12) << "Score"
            << "Result\n";

        outputFile << "----------------------------------------\n";

        for (int i = 0; i < size; i++) {
            outputFile << std::left
                << std::setw(20) << students[i].name
                << std::setw(12) << std::fixed
                << std::setprecision(2) << students[i].score;

            if (students[i].score >= 70) {
                outputFile << "Passing\n";
            }
            else {
                outputFile << "Needs Improvement\n";
            }
        }

        outputFile << "----------------------------------------\n";
        outputFile << "Class Average: " << average << "\n";

        outputFile.close();

        std::cout << "\nReport saved to student_report.txt\n";
    }
    else {
        std::cout << "\nError saving report.\n";
    }
}

int main() {
    const int SIZE = 3;

    Student students[SIZE];

    std::cout << "CIS 5 STUDENT SCORE PROGRAM\n\n";

    for (int i = 0; i < SIZE; i++) {
        std::cout << "Student " << i + 1 << "\n";
        inputStudent(students[i]);
        std::cout << "\n";
    }

    double average = calculateAverage(students, SIZE);

    printReport(students, SIZE, average);

    saveReport(students, SIZE, average);

    return 0;
}
