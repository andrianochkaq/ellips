#include <fstream>
#include <iostream>

#include "Ellipse.h"
#include "List.h"
#include "Exceptions.h"
#include "Test.h"

using namespace std;

int inputInt(int min, int max) {

    int value;

    while (true) {

        cin >> value;

        if (cin.fail()) {

            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid input! Try again: ";
            continue;
        }

        if (value < min || value > max) {

            cout << "Enter number from "
                << min << " to " << max
                << ": ";

            continue;
        }

        return value;
    }
}

double inputDouble() {

    double value;

    while (true) {

        cin >> value;

        if (cin.fail()) {

            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid number! Try again: ";

            continue;
        }

        return value;
    }
}

List<Ellipse> filter( List<Ellipse>& list, double e_max) {

    List<Ellipse> result;

    for (auto& e : list) {

        if (e.eccentricity() < e_max) {
            result.push_back(e);
        }
    }

    return result;
}

List<Ellipse> readFile(const string& name) {

    ifstream f(name);

    if (!f) {
        throw EllipseException("File not found");
    }

    List<Ellipse> list;

    double x, y, a, b;

    while (f >> x >> y >> a >> b) {

        Ellipse e(Point(x, y), a, b);

        if (!e.isValid()) {

            cout << "Invalid ellipse skipped\n";
            continue;
        }

        list.push_back(e);
    }

    return list;
}

int main() {

    try {

        List<Ellipse> list = readFile("example.txt");

        int choice;

        do {

            cout << "\n===== MENU =====\n";
            cout << "1. Show all ellipses\n";
            cout << "2. Sort by area\n";
            cout << "3. Filter by eccentricity\n";
            cout << "4. Add ellipse\n";
            cout << "5. Remove ellipse\n";
            cout << "6. Save all to file\n";
            cout << "7. Run functional test\n";
            cout << "0. Exit\n";

            cout << "Choose: ";

            choice = inputInt(0, 7);

            switch (choice) {

            case 1: {

                cout << "\nEllipses:\n";

                int index = 0;

                for (auto& e : list) {

                    cout << index << ": " << e << "\n";

                    index++;
                }

                break;
            }

            case 2: {

                list.sort([](const Ellipse& a, const Ellipse& b) {

                    return a.area() > b.area();

                    });

                cout << "Sorted successfully!\n";

                break;
            }

            case 3: {

                cout << "Enter max eccentricity: ";

                double limit = inputDouble();

                auto filtered = filter(list, limit);

                cout << "\nFiltered list:\n";

                for (auto& e : filtered) {
                    cout << e << "\n";
                }

                break;
            }

            case 4: {

                double x, y, a, b;

                cout << "Enter x: ";
                x = inputDouble();

                cout << "Enter y: ";
                y = inputDouble();

                cout << "Enter a: ";
                a = inputDouble();

                cout << "Enter b: ";
                b = inputDouble();

                Ellipse e(Point(x, y), a, b);

                if (!e.isValid()) {

                    cout << "Invalid ellipse!\n";
                    break;
                }

                list.push_back(e);

                cout << "Ellipse added!\n";

                break;
            }

            case 5: {

                cout << "Enter index to remove: ";

                int index = inputInt(0, 1000);

                int current = 0;

                bool found = false;

                for (auto it = list.begin(); it != list.end(); ++it) {

                    if (current == index) {

                        list.remove(it);

                        cout << "Ellipse removed!\n";

                        found = true;

                        break;
                    }

                    current++;
                }

                if (!found) {
                    cout << "Invalid index!\n";
                }

                break;
            }

            case 6: {

                ofstream out("output.txt");

                if (!out) {

                    cout << "File error!\n";
                    break;
                }

                out << "Ellipses:\n";

                for (auto& e : list) {
                    out << e << "\n";
                }

                cout << "Saved to output.txt\n";

                break;
            }

            case 7: {

                functional_test_split_ellipses();

                break;
            }

            case 0: {

                cout << "Goodbye!\n";

                break;
            }

            default:

                cout << "Invalid choice!\n";
            }

        } while (choice != 0);
    }

    catch (const EllipseException& e) {

        cout << "Custom error: " << e.what() << "\n";
    }

    catch (const exception& e) {

        cout << "System error: " << e.what() << "\n";
    }

    return 0;
}