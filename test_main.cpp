#include <gtest/gtest.h>
#include "main.cpp"

// Тест 1: обчислення середнього бала
TEST(StudentTest, Average){
    Student s = {"Ivanenko", 2, ComputerScience, 5, 4, 3};

    EXPECT_DOUBLE_EQ(Average(s), 4.0);
}

// Тест 2: фізичне сортування студентів
TEST(StudentTest, SortStudents){
    Student students[4] = {
        {"Petrenko", 2, ComputerScience, 5, 4, 3},
        {"Ivanenko", 2, Informatics, 4, 5, 3},
        {"Shevchenko", 2, MathematicsEconomics, 3, 3, 3},
        {"Bondar", 2, PhysicsInformatics, 5, 5, 5}
    };

    SortStudents(students, 4);

    EXPECT_EQ(students[0].surname, "Shevchenko");
    EXPECT_EQ(students[1].surname, "Petrenko");
    EXPECT_EQ(students[2].surname, "Ivanenko");
    EXPECT_EQ(students[3].surname, "Bondar");
}

// Тест 3: сортування за однакового середнього бала
TEST(StudentTest, SortByMathematics){
    Student students[3] = {
        {"Petrenko", 2, ComputerScience, 5, 4, 3},
        {"Ivanenko", 2, Informatics, 4, 5, 3},
        {"Bondar", 2, PhysicsInformatics, 5, 4, 3}
    };

    SortStudents(students, 3);

    EXPECT_EQ(students[0].surname, "Bondar");
    EXPECT_EQ(students[1].surname, "Petrenko");
    EXPECT_EQ(students[2].surname, "Ivanenko");
}

// Тест 4: індексне сортування
TEST(StudentTest, IndexSort){
    Student students[4] = {
        {"Petrenko", 2, ComputerScience, 5, 4, 3},
        {"Ivanenko", 2, Informatics, 4, 5, 3},
        {"Shevchenko", 2, MathematicsEconomics, 3, 3, 3},
        {"Bondar", 2, PhysicsInformatics, 5, 5, 5}
    };

    int index[4];

    IndexSort(students, index, 4);

    EXPECT_EQ(index[0], 2);
    EXPECT_EQ(index[1], 0);
    EXPECT_EQ(index[2], 1);
    EXPECT_EQ(index[3], 3);

    // Перевіряємо, що початковий масив не змінився
    EXPECT_EQ(students[0].surname, "Petrenko");
}

// Тест 5: бінарний пошук існуючого студента
TEST(StudentTest, BinarySearchFound){
    Student students[3] = {
        {"Petrenko", 2, ComputerScience, 5, 4, 3},
        {"Ivanenko", 2, Informatics, 4, 5, 3},
        {"Bondar", 2, PhysicsInformatics, 5, 5, 5}
    };

    SortStudents(students, 3);

    Student key = {"Ivanenko", 2, Informatics, 4, 5, 3};

    EXPECT_EQ(BinarySearch(students, 3, key), 1);
}

// Тест 6: бінарний пошук відсутнього студента
TEST(StudentTest, BinarySearchNotFound){
    Student students[3] = {
        {"Petrenko", 2, ComputerScience, 5, 4, 3},
        {"Ivanenko", 2, Informatics, 4, 5, 3},
        {"Bondar", 2, PhysicsInformatics, 5, 5, 5}
    };

    SortStudents(students, 3);

    Student key = {"Kovalenko", 2, ComputerScience, 4, 4, 4};

    EXPECT_EQ(BinarySearch(students, 3, key), -1);
}

// Тест 7: бінарний пошук у масиві з одним студентом
TEST(StudentTest, BinarySearchOneStudent){
    Student students[1] = {
        {"Ivanenko", 2, ComputerScience, 5, 5, 5}
    };

    Student key = {"Ivanenko", 2, ComputerScience, 5, 5, 5};

    EXPECT_EQ(BinarySearch(students, 1, key), 0);
}