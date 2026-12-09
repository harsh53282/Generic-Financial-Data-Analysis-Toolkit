
#include <iostream>
#include <iomanip>
#include <stdexcept>
using namespace std;

// Exception Class
class EmptySeriesException : public runtime_error {
public:
    EmptySeriesException()
        : runtime_error("Error: Series is empty!") {}
};

// Function Template: Maximum
template <typename T>
T getMaximum(T arr[], int n) {
    if (n <= 0)
        throw EmptySeriesException();

    T maximum = arr[0];

    for (int i = 1; i < n; i++) {
        if (arr[i] > maximum)
            maximum = arr[i];
    }

    return maximum;
}

// Function Template: Minimum
template <typename T>
T getMinimum(T arr[], int n) {
    if (n <= 0)
        throw EmptySeriesException();

    T minimum = arr[0];

    for (int i = 1; i < n; i++) {
        if (arr[i] < minimum)
            minimum = arr[i];
    }

    return minimum;
}

// Function Template: Average
template <typename T>
double getAverage(T arr[], int n) {
    if (n <= 0)
        throw EmptySeriesException();

    double sum = 0;

    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }

    return sum / n;
}

// Function Template: Moving Average
template <typename T>
void movingAverage(T arr[], int n, int window) {
    if (n == 0)
        throw EmptySeriesException();

    if (window <= 0 || window > n)
        throw invalid_argument("Invalid moving average window!");

    cout << "Moving Average (Window " << window << "): ";

    for (int i = 0; i <= n - window; i++) {
        double sum = 0;

        for (int j = 0; j < window; j++) {
            sum += arr[i + j];
        }

        cout << fixed << setprecision(2)
             << sum / window << " ";
    }

    cout << endl;
}

// Class Template: Series
template <typename T>
class Series {
private:
    T* data;
    int size;
    int capacity;

    void resize() {
        capacity *= 2;

        T* newData = new T[capacity];

        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
    }

public:

    // Constructor
    Series(int initialCapacity = 2) {
        if (initialCapacity <= 0)
            throw invalid_argument("Capacity must be positive!");

        size = 0;
        capacity = initialCapacity;
        data = new T[capacity];
    }

    // Destructor
    ~Series() {
        delete[] data;
    }

    // Add element
    void add(T value) {
        if (size == capacity) {
            resize();
        }

        data[size++] = value;
    }

    // Get element
    T get(int index) const {
        if (index < 0 || index >= size)
            throw out_of_range("Invalid index!");

        return data[index];
    }

    // Get Maximum
    T getMax() const {
        if (size == 0)
            throw EmptySeriesException();

        return getMaximum(data, size);
    }

    // Get Minimum
    T getMin() const {
        if (size == 0)
            throw EmptySeriesException();

        return getMinimum(data, size);
    }

    // Get Average
    double average() const {
        if (size == 0)
            throw EmptySeriesException();

        return getAverage(data, size);
    }

    // Get Size
    int getSize() const {
        return size;
    }

    // Display Series
    void display() const {
        for (int i = 0; i < size; i++) {
            cout << data[i] << " ";
        }
        cout << endl;
    }

    // Moving Average
    void showMovingAverage(int window) const {
        movingAverage(data, size, window);
    }
};

// Main Function
int main() {

    try {
        cout << fixed << setprecision(2);

        // Integer Dataset
        Series<int> dailyUnits;

        dailyUnits.add(100);
        dailyUnits.add(150);
        dailyUnits.add(120);
        dailyUnits.add(180);
        dailyUnits.add(200);

        // Float Dataset
        Series<float> stockPrices;

        stockPrices.add(120.5f);
        stockPrices.add(125.7f);
        stockPrices.add(122.3f);
        stockPrices.add(130.8f);
        stockPrices.add(135.2f);

        // Double Dataset
        Series<double> turnover;

        turnover.add(25000.50);
        turnover.add(28000.75);
        turnover.add(26500.25);
        turnover.add(30000.80);
        turnover.add(32000.60);

        // Integer Analysis
        cout << "\n========== DAILY UNITS (INT) ==========\n";
        cout << "Values: ";
        dailyUnits.display();

        cout << "Maximum: " << dailyUnits.getMax() << endl;
        cout << "Minimum: " << dailyUnits.getMin() << endl;
        cout << "Average: " << dailyUnits.average() << endl;

        dailyUnits.showMovingAverage(3);

        // Float Analysis
        cout << "\n========== STOCK PRICES (FLOAT) ==========\n";
        cout << "Values: ";
        stockPrices.display();

        cout << "Maximum: " << stockPrices.getMax() << endl;
        cout << "Minimum: " << stockPrices.getMin() << endl;
        cout << "Average: " << stockPrices.average() << endl;

        stockPrices.showMovingAverage(3);

        // Double Analysis
        cout << "\n========== TURNOVER (DOUBLE) ==========\n";
        cout << "Values: ";
        turnover.display();

        cout << "Maximum: " << turnover.getMax() << endl;
        cout << "Minimum: " << turnover.getMin() << endl;
        cout << "Average: " << turnover.average() << endl;

        turnover.showMovingAverage(3);

        // Comparison Table
        cout << "\n========== COMPARISON TABLE ==========\n";

        cout << left
             << setw(15) << "Data Type"
             << setw(15) << "Maximum"
             << setw(15) << "Minimum"
             << setw(15) << "Average" << endl;

        cout << "------------------------------------------------------------\n";

        cout << left
             << setw(15) << "INT"
             << setw(15) << dailyUnits.getMax()
             << setw(15) << dailyUnits.getMin()
             << setw(15) << dailyUnits.average() << endl;

        cout << left
             << setw(15) << "FLOAT"
             << setw(15) << stockPrices.getMax()
             << setw(15) << stockPrices.getMin()
             << setw(15) << stockPrices.average() << endl;

        cout << left
             << setw(15) << "DOUBLE"
             << setw(15) << turnover.getMax()
             << setw(15) << turnover.getMin()
             << setw(15) << turnover.average() << endl;

    }

    catch (const exception& e) {
        cout << "\nException: " << e.what() << endl;
    }

    return 0;
}
