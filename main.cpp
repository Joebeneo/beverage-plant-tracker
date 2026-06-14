// Beverage Plant Operations Tracker
// Single-file C++ console application.
// Concept: ONLY <iostream> is included (string comes in transitively with using namespace std).
#include <iostream>

// Concept: using namespace std (no std:: prefixes anywhere below)
using namespace std;

// ===================================================================
// Concept: Namespaces  -> "Plant" holds all the production-line types
// ===================================================================
namespace Plant {

    // Concept: Constants & literals (a plant-wide configuration constant)
    const int MAX_LINES = 10;             // constant integer literal
    const double STANDARD_SHIFT_HOURS = 8.0; // constant double literal

    // ===============================================================
    // Concept: Abstract base class + Encapsulation
    //          ProductionLine is abstract because of a pure virtual.
    // ===============================================================
    class ProductionLine {
    protected:
        // Concept: Encapsulation (protected data shared with derived classes)
        string lineName;   // data type: string
        int batchCount;    // data type: int

    public:
        // Concept: Default constructor (NOT parameterized — objects are
        //          configured later via setters / direct assignment in main)
        ProductionLine() {
            lineName = "Unnamed Line";
            batchCount = 0;
        }

        // Concept: Virtual destructor in base class
        virtual ~ProductionLine() {
            cout << "[Destructor] Cleaning up line: " << lineName << endl;
        }

        // Concept: Encapsulation (public getters/setters for private-ish state)
        void setLineName(string name) { lineName = name; }
        string getLineName() { return lineName; }
        void setBatchCount(int count) { batchCount = count; }
        int getBatchCount() { return batchCount; }

        // Concept: Method overloading (same name, different parameter lists)
        void logProduction(int batches) {
            batchCount = batchCount + batches; // Concept: Arithmetic operator (+)
            cout << "Logged " << batches << " batch(es) to " << lineName << endl;
        }
        void logProduction(int batches, string note) {
            batchCount = batchCount + batches;
            cout << "Logged " << batches << " batch(es) to " << lineName
                 << " | Note: " << note << endl;
        }

        // Concept: Operator overloading (+ combines the batch totals of two lines)
        int operator+(ProductionLine &other) {
            return batchCount + other.batchCount;
        }

        // Concept: Pure virtual function (makes the class abstract)
        virtual void generateReport() = 0;
    };

    // ===============================================================
    // Concept: Single + Hierarchical inheritance
    //          CarbonatedLine derives from ProductionLine.
    // ===============================================================
    class CarbonatedLine : public ProductionLine {
    private:
        // Concept: Encapsulation (private members specific to this line)
        int bottlesPerMin;
        double co2Pressure;

    public:
        CarbonatedLine() {            // default constructor
            bottlesPerMin = 0;
            co2Pressure = 0.0;
        }
        ~CarbonatedLine() {           // Concept: Destructor in derived class
            cout << "[Destructor] Carbonated line shutting down." << endl;
        }

        void setBottlesPerMin(int b) { bottlesPerMin = b; }
        void setCo2Pressure(double p) { co2Pressure = p; }
        int getBottlesPerMin() { return bottlesPerMin; }
        double getCo2Pressure() { return co2Pressure; }

        // Concept: Runtime polymorphism via overriding the virtual function
        void generateReport() {
            cout << "--- Carbonated Line Report ---" << endl;
            cout << "Name        : " << lineName << endl;
            cout << "Batches     : " << batchCount << endl;
            cout << "Bottles/min : " << bottlesPerMin << endl;
            cout << "CO2 Pressure: " << co2Pressure << " bar" << endl;
        }
    };

    // ===============================================================
    // Concept: Hierarchical inheritance (second class from same base)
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

        // Concept: Runtime polymorphism (overridden virtual function)
        void generateReport() {
            cout << "--- Non-Carbonated Line Report ---" << endl;
            cout << "Name        : " << lineName << endl;
            cout << "Batches     : " << batchCount << endl;
            cout << "Volume      : " << volumeLiters << " L" << endl;
            cout << "Temperature : " << temperature << " C" << endl;
        }
    };

    // ===============================================================
    // Concept: Multilevel inheritance
    //          FlavoredCarbonatedLine -> CarbonatedLine -> ProductionLine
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

        // Concept: Virtual function overriding at the deepest level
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
// Concept: Second namespace -> "Report" holds free reporting helpers
// ===================================================================
namespace Report {

    // Concept: Function overloading (free functions, same name)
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

    // Concept: References (the line is passed by reference and updated in place)
    void applyBonusBatches(Plant::ProductionLine &line, int &bonus) {
        // Concept: Relational + logical operators decide if bonus applies
        if (bonus > 0 && bonus <= 100) {
            line.logProduction(bonus, "Auto bonus batches");
        } else {
            cout << "No valid bonus to apply." << endl;
        }
    }

} // namespace Report

// ===================================================================
// main — program entry point and menu loop
// ===================================================================
int main() {
    // Concept: Arrays — fixed-size array of base class pointers (max 10)
    Plant::ProductionLine *lines[Plant::MAX_LINES];
    int lineCount = 0; // Concept: Variable (int)

    int choice; // menu selection variable

    Report::printHeader();

    // Concept: do-while loop drives the menu
    do {
        cout << endl;
        cout << "1. Add Production Entry" << endl;
        cout << "2. View All Lines" << endl;
        cout << "3. Generate Summary Report" << endl;
        cout << "4. Combine Two Lines" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        // Concept: switch statement on the menu choice
        switch (choice) {

            case 1: {
                // Concept: if/else guards the array capacity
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
                cin.ignore();
                getline(cin, name);
                cout << "Initial batch count: ";
                cin >> batches;

                // Concept: switch building the correct derived object
                if (type == 1) {
                    // Concept: Direct member assignment in main via setters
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
                    // Concept: Runtime polymorphism — store derived in base pointer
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
                // Concept: if/else handles the empty case
                if (lineCount == 0) {
                    cout << "No lines recorded yet." << endl;
                    break;
                }
                // Concept: for loop iterates the array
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
                // Concept: Runtime polymorphism — base pointer array calls the
                //          correct overridden generateReport() for each object.
                int i = 0;
                // Concept: while loop walking the pointer array
                while (i < lineCount) {
                    lines[i]->generateReport();
                    cout << endl;
                    i++;
                }
                break;
            }

            case 4: {
                // Concept: Operator overloading demonstration (+ combines totals)
                if (lineCount < 2) {
                    cout << "Need at least 2 lines to combine." << endl;
                    break;
                }
                int a, b;
                cout << "First line index (1-" << lineCount << "): ";
                cin >> a;
                cout << "Second line index (1-" << lineCount << "): ";
                cin >> b;

                // Concept: Relational/logical validation of input indices
                if (a < 1 || a > lineCount || b < 1 || b > lineCount) {
                    cout << "Invalid indices." << endl;
                    break;
                }

                // Concept: Operator + invoked through references to base objects
                int combined = (*lines[a - 1]) + (*lines[b - 1]);
                cout << "Combined batch total of "
                     << lines[a - 1]->getLineName() << " and "
                     << lines[b - 1]->getLineName() << " = "
                     << combined << endl;

                // Concept: References used to apply a bonus by reference
                int bonus = combined / 10; // Concept: Arithmetic (integer division)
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

    // Concept: for loop frees every dynamically allocated object,
    //          triggering the virtual destructors (cleanup).
    for (int i = 0; i < lineCount; i++) {
        delete lines[i];
    }

    cout << "Goodbye." << endl;
    return 0;
}
