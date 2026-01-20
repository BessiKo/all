#include <chrono>
#include <iostream>
#include <random>
#include <thread>
#include <vector>

using namespace std;

struct SessionResult {
    int semester;
    string discipline;
    int grade;
};

struct Student {
    string fio;
    string group;
    vector<SessionResult> results;
};

void calculateAverage(const vector<Student>& students, const string& targetGroup, int targetSemestr,
                      int& sum, int& count, int start, int end) {
    for (int i = start; i < end; i++) {
        if (students[i].group == targetGroup) {
            for (const auto& res : students[i].results) {
                if (res.semester == targetSemestr) {
                    sum += res.grade;
                    count++;
                }
            }
        }
    }
}

vector<Student> generateStudents(int n, const vector<string> subjects, int semesters) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(0, 3);

    vector<Student> students;

    for (int i = 0; i < n; i++) {
        string fio = "Student_" + to_string(i);
        string group = i % 2 == 0 ? "Г" : "Д";

        vector<SessionResult> results;
        for (int j = 0; j < subjects.size(); j++) {
            string discipline = subjects[j];

            for (int k = 0; k < semesters; k++) {
                int semester = k;

                int grade = 2 + dist(gen);

                SessionResult newResult{semester, discipline, grade};

                results.push_back(newResult);
            }
        }

        Student newStudent{fio, group, results};
        students.push_back(newStudent);
    }

    return students;
}

int main() {
    cout << "кол-во семестров: ";
    int countSemestr = 0;
    cin >> countSemestr;
    cout << endl;

    cout << "целевой семестр: ";
    int semestr = 0;
    cin >> semestr;
    cout << endl;

    cout << "целевая группа: ";
    string group = "";
    cin >> group;
    cout << endl;

    cout << "кол-во студентов: ";
    int countStudent = 0;
    cin >> countStudent;
    cout << endl;

    cout << "кол-во дисциплин: ";
    int countDis = 0;
    cin >> countDis;
    cout << endl;

    vector<string> dis(countDis, "");

    cout << "введите дисциплины через пробел: ";
    for (string& el : dis) {
        string s = "";
        cin >> s;
        el = s;
    }

    vector<Student> students = generateStudents(countStudent, dis, countSemestr);

    cout << "кол-во потоков" << endl;
    int countThread = 0;
    cin >> countThread;
    cout << endl;

    vector<int> sum(countThread, 0);
    vector<int> count(countThread, 0);

    int obrabThread = countStudent / countThread;

    vector<thread> threads;

    auto time1 = chrono::high_resolution_clock::now();
    for (int i = 0; i < countThread; i++) {
        int start = obrabThread * i;
        int end = i != countThread - 1 ? obrabThread * (i + 1) : countStudent;

        threads.emplace_back(calculateAverage, ref(students), ref(group), semestr, ref(sum[i]),
                             ref(count[i]), start, end);
    }

    for (thread& th : threads) {
        th.join();
    }

    auto time2 = chrono::high_resolution_clock::now();

    // однопоточная

    int summ = 0;
    int countt = 0;

    auto time3 = chrono::high_resolution_clock::now();
    calculateAverage(students, group, semestr, summ, countt, 0, countStudent);
    auto time4 = chrono::high_resolution_clock::now();

    cout << "однопоточная: " << chrono::duration(time4 - time3).count() << endl;
    cout << "многопоточная: " << chrono::duration(time2 - time1).count() << endl;
}
