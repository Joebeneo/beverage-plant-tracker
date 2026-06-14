// Beverage Plant Operations Tracker
// A single file C++ console program that keeps track of beverage production lines.
// Note about includes: only <iostream> is added here. The string type still works
// because it comes along with the standard library once we open the std namespace.
#include <iostream>

// Opening the std namespace lets us write cout and string without the std:: prefix.
using namespace std;

// ===================================================================
// The Plant namespace gathers every production line class in one group
// so the names stay organized and do not clash with other code.
// ===================================================================
namespace Plant {

    // A constant keeps the same value for the whole run of the program.
    const int MAX_LINES = 10;                // largest number of lines we can store
    const double STANDARD_SHIFT_HOURS = 8.0; // length of one normal work shift

    // ===============================================================
    // ProductionLine is an abstract base class. You cannot create an
    // object from it directly because it holds a pure virtual function
    // near the bottom. Its job is to act as a common parent.
    // ===============================================================
    class ProductionLine {
    protected:
        // Protected members can be used by the child classes but not by code
        // outside this family of classes. This is part of encapsulation.
        string lineName;   // text label for the line
        int batchCount;    // how many batches the line has produced

    public:
        // Default constructor. It only sets safe starting values. The real data
        // gets filled in later through the setter methods instead of the constructor.
        ProductionLine() {
            lineName = "Unnamed Line";
            batchCount = 0;
        }

        // The destructor is virtual. That way, deleting an object through a base
        // class pointer still calls the matching child destructor first.
        virtual ~ProductionLine() {
            cout << "[Destructor] Cleaning up line: " << lineName << endl;
        }

        // Getters and setters give controlled access to the private data.
        // Other code reads or changes the values only through these methods.
        void setLineName(string name) { lineName = name; }
        string getLineName() { return lineName; }
        void setBatchCount(int count) { batchCount = count; }
        int getBatchCount() { return batchCount; }

        // Two methods share the name logProduction but take different parameters.
        // Reusing one name with different argument lists is called method overloading.
        void logProduction(int batches) {
            batchCount = batchCount + batches; // addition updates the running total
            cout << "Logged " << batches << " batch(es) to " << lineName << endl;
        }
        void logProduction(int batches, string note) {
            batchCount = batchCount + batches;
            cout << "Logged " << batches << " batch(es) to " << lineName
                 << " | Note: " << note << endl;
        }

        // Here we give the + operator a new meaning. Writing lineA + lineB now
        // returns the sum of their batch totals. This is operator overloading.
        int operator+(ProductionLine &other) {
            return batchCount + other.batchCount;
        }

        // A pure virtual function. The "= 0" part means every child must write its
        // own version, and it is what turns this class into an abstract class.
        virtual void generateReport() = 0;
    };

    // ===============================================================
    // CarbonatedLine is built on top of ProductionLine. One child from
    // one parent is single inheritance. Because a second class below
    // also uses the same parent, the overall design is hierarchical.
    // ===============================================================
    class CarbonatedLine : public ProductionLine {
    private:
        // Private data that only a carbonated line needs to remember.
        int bottlesPerMin;
        double co2Pressure;

    public:
        CarbonatedLine() {            // default constructor sets starting values
            bottlesPerMin = 0;
            co2Pressure = 0.0;
        }
        ~CarbonatedLine() {           // child destructor, runs before the parent one
            cout << "[Destructor] Carbonated line shutting down." << endl;
        }

        void setBottlesPerMin(int b) { bottlesPerMin = b; }
        void setCo2Pressure(double p) { co2Pressure = p; }
        int getBottlesPerMin() { return bottlesPerMin; }
        double getCo2Pressure() { return co2Pressure; }

        // This is the carbonated version of generateReport. When the program calls
        // it through a base pointer, it picks this version on its own at run time.
        // That behavior is runtime polymorphism.
        void generateReport() {
            cout << "--- Carbonated Line Report ---" << endl;
            cout << "Name        : " << lineName << endl;
            cout << "Batches     : " << batchCount << endl;
            cout << "Bottles/min : " << bottlesPerMin << endl;
            cout << "CO2 Pressure: " << co2Pressure << " bar" << endl;
        }
    };

    // ===============================================================
    // A second child of ProductionLine. Two classes sharing the same
    // parent is what makes the structure hierarchical.
    // ===============================================================
    class NonCarbonatedLine : public ProductionLine {
    private:
        double volumeLiters;
        double temperature;

    public:
        NonCarbonatedLine() {
            volumeLiters = 0.0;
            temperature = 0.0;
        }
        ~NonCarbonatedLine() {
            cout << "[Destructor] Non-carbonated line shutting down." << endl;
        }

        void setVolumeLiters(double v) { volumeLiters = v; }
        void setTemperature(double t) { temperature = t; }
        double getVolumeLiters() { return volumeLiters; }
        double getTemperature() { return temperature; }

        // The non carbonated version of the report. Each child answers the same
        // call in its own way.
        void generateReport() {
            cout << "--- Non-Carbonated Line Report ---" << endl;
            cout << "Name        : " << lineName << endl;
            cout << "Batches     : " << batchCount << endl;
            cout << "Volume      : " << volumeLiters << " L" << endl;
            cout << "Temperature : " << temperature << " C" << endl;
        }
    };

    // ===============================================================
    // FlavoredCarbonatedLine inherits from CarbonatedLine, which itself
    // inherits from ProductionLine. A chain of inheritance like this is
    // called multilevel inheritance.
    // ===============================================================
    class FlavoredCarbonatedLine : public CarbonatedLine {
    private:
        string flavorName;

    public:
        FlavoredCarbonatedLine() {
            flavorName = "Plain";
        }
        ~FlavoredCarbonatedLine() {
            cout << "[Destructor] Flavored carbonated line shutting down." << endl;
        }

        void setFlavorName(string f) { flavorName = f; }
        string getFlavorName() { return flavorName; }

        // The deepest class in the chain provides its own report as well. It reuses
        // the parent getters to show the carbonation details.
        void generateReport() {
            cout << "--- Flavored Carbonated Line Report ---" << endl;
            cout << "Name        : " << lineName << endl;
            cout << "Flavor      : " << flavorName << endl;
            cout << "Batches     : " << batchCount << endl;
            cout << "Bottles/min : " << getBottlesPerMin() << endl;
            cout << "CO2 Pressure: " << getCo2Pressure() << " bar" << endl;
        }
    };

} // namespace Plant

// ===================================================================
// A separate namespace named Report that holds small helper functions
// for printing. Splitting it out keeps the printing logic on its own.
// ===================================================================
namespace Report {

    // Two functions with the same name but different parameters. With plain
    // functions this is called function overloading.
    void printHeader() {
        cout << "==============================" << endl;
        cout << "  Beverage Plant Tracker" << endl;
        cout << "==============================" << endl;
    }
    void printHeader(string title) {
        cout << "==============================" << endl;
        cout << "  " << title << endl;
        cout << "==============================" << endl;
    }

    // The line comes in by reference, so any change made inside this function
    // affects the real object back in main. The bonus value is passed by reference too.
    void applyBonusBatches(Plant::ProductionLine &line, int &bonus) {
        // The check below uses relational and logical operators together to decide
        // whether the bonus is allowed.
        if (bonus > 0 && bonus <= 100) {
            line.logProduction(bonus, "Auto bonus batches");
        } else {
            cout << "No valid bonus to apply." << endl;
        }
    }

} // namespace Report

// ===================================================================
// main is where the program begins and where the menu loop lives.
// ===================================================================
int main() {
    // An array that can hold up to ten pointers to ProductionLine. Keeping pointers
    // to the base type lets us store the different line types side by side.
    Plant::ProductionLine *lines[Plant::MAX_LINES];
    int lineCount = 0; // how many lines are stored so far

    int choice; // the menu number the user types

    Report::printHeader();

    // A do-while loop shows the menu at least once and keeps looping until exit.
    do {
        cout << endl;
        cout << "1. Add Production Entry" << endl;
        cout << "2. View All Lines" << endl;
        cout << "3. Generate Summary Report" << endl;
        cout << "4. Combine Two Lines" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        // The switch picks an action based on the number the user entered.
        switch (choice) {

            case 1: {
                // Stop here with an if check when the array is already full.
                if (lineCount >= Plant::MAX_LINES) {
                    cout << "Storage full! Cannot add more lines." << endl;
                    break;
                }

                int type;
                cout << "Select line type:" << endl;
                cout << "  1 = Carbonated" << endl;
                cout << "  2 = Non-Carbonated" << endl;
                cout << "  3 = Flavored Carbonated" << endl;
                cout << "Type: ";
                cin >> type;

                string name;
                int batches;
                cout << "Line name: ";
                cin.ignore(); // clear the leftover newline before reading a full line
                getline(cin, name); // getline lets the name contain spaces
                cout << "Initial batch count: ";
                cin >> batches;

                // Depending on the type, build the right object and fill it in.
                if (type == 1) {
                    // Create the object, then set each value with its setter method.
                    Plant::CarbonatedLine *c = new Plant::CarbonatedLine();
                    c->setLineName(name);
                    c->setBatchCount(batches);
                    int bpm; double co2;
                    cout << "Bottles per minute: ";
                    cin >> bpm;
                    cout << "CO2 pressure (bar): ";
                    cin >> co2;
                    c->setBottlesPerMin(bpm);
                    c->setCo2Pressure(co2);
                    // Store the child object inside a base class pointer.
                    lines[lineCount] = c;
                    lineCount++;
                }
                else if (type == 2) {
                    Plant::NonCarbonatedLine *n = new Plant::NonCarbonatedLine();
                    n->setLineName(name);
                    n->setBatchCount(batches);
                    double vol; double temp;
                    cout << "Volume (liters): ";
                    cin >> vol;
                    cout << "Temperature (C): ";
                    cin >> temp;
                    n->setVolumeLiters(vol);
                    n->setTemperature(temp);
                    lines[lineCount] = n;
                    lineCount++;
                }
                else if (type == 3) {
                    Plant::FlavoredCarbonatedLine *f = new Plant::FlavoredCarbonatedLine();
                    f->setLineName(name);
                    f->setBatchCount(batches);
                    int bpm; double co2; string flavor;
                    cout << "Bottles per minute: ";
                    cin >> bpm;
                    cout << "CO2 pressure (bar): ";
                    cin >> co2;
                    cout << "Flavor name: ";
                    cin.ignore();
                    getline(cin, flavor);
                    f->setBottlesPerMin(bpm);
                    f->setCo2Pressure(co2);
                    f->setFlavorName(flavor);
                    lines[lineCount] = f;
                    lineCount++;
                }
                else {
                    cout << "Invalid line type." << endl;
                    break;
                }

                cout << "Entry added successfully." << endl;
                break;
            }

            case 2: {
                Report::printHeader("All Production Lines");
                // Handle the empty case first so we do not print an empty list.
                if (lineCount == 0) {
                    cout << "No lines recorded yet." << endl;
                    break;
                }
                // A for loop steps through the array and prints a short line each time.
                for (int i = 0; i < lineCount; i++) {
                    cout << "[" << (i + 1) << "] "
                         << lines[i]->getLineName()
                         << " | Batches: " << lines[i]->getBatchCount()
                         << endl;
                }
                break;
            }

            case 3: {
                Report::printHeader("Summary Report");
                if (lineCount == 0) {
                    cout << "No lines to report." << endl;
                    break;
                }
                // This is the main polymorphism demo. The same call on a base pointer
                // runs whichever generateReport belongs to the actual object.
                int i = 0;
                // A while loop moves through the pointer array one item at a time.
                while (i < lineCount) {
                    lines[i]->generateReport();
                    cout << endl;
                    i++;
                }
                break;
            }

            case 4: {
                // This option shows the overloaded + operator at work.
                if (lineCount < 2) {
                    cout << "Need at least 2 lines to combine." << endl;
                    break;
                }
                int a, b;
                cout << "First line index (1-" << lineCount << "): ";
                cin >> a;
                cout << "Second line index (1-" << lineCount << "): ";
                cin >> b;

                // Validate both indices using relational and logical operators.
                if (a < 1 || a > lineCount || b < 1 || b > lineCount) {
                    cout << "Invalid indices." << endl;
                    break;
                }

                // Calling + on the two objects returns their combined batch total.
                int combined = (*lines[a - 1]) + (*lines[b - 1]);
                cout << "Combined batch total of "
                     << lines[a - 1]->getLineName() << " and "
                     << lines[b - 1]->getLineName() << " = "
                     << combined << endl;

                // Pass a line by reference so the bonus is added to the real object.
                int bonus = combined / 10; // integer division drops the remainder
                Report::applyBonusBatches(*lines[a - 1], bonus);
                break;
            }

            case 5:
                cout << "Exiting tracker..." << endl;
                break;

            default:
                cout << "Unknown option. Try again." << endl;
                break;
        }

    } while (choice != 5);

    // One last for loop deletes every object we created. Deleting through a base
    // pointer triggers the virtual destructors, so the memory is freed cleanly.
    for (int i = 0; i < lineCount; i++) {
        delete lines[i];
    }

    cout << "Goodbye." << endl;
    return 0;
}
