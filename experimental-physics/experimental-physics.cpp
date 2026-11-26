#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <sstream>
using namespace std;

struct DataMatrix{
    int rows;
    int cols;
    string unit;
    vector<vector<double>> data;
    DataMatrix(int r, int c, string u) : rows(r), cols(c), unit(u), data(r, vector<double>(c)) {}
    void read_from_console() {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                cin >> data[i][j];
            }
        }
    }
};

double average_value(vector<double> input) {
    double output = 0;
    cout << "(";
    for (int i = 0; i < input.size(); i++) {
        output += input.at(i);
        if (i != input.size() - 1) { cout << input.at(i) << "+"; }
        else cout << input.at(i);
    }

    cout << ")/" << input.size() << "=";
    output = static_cast<double>(output / input.size());
    cout << output << endl;
    return output;
}
vector<double> average_value_array(vector<vector<double>> data_matrix, int n) {
    vector<double> output;
    for (int i = 0; i < n; i++) {
        cout << i + 1 << " value:\n";
        output.push_back(average_value(data_matrix.at(i)));
        cout << endl;
    }
    return output;
}

// Standard Error of the Mean
vector<double> SEM(const DataMatrix in, vector<double> average, double k_student) {
    vector<double> output;
    int n = in.cols;
    for (int i = 0; i < in.rows; i++) {
        double sum = 0;
        cout << "&\\text{" << i + 1 << " value: }\n";
        for (int j = 0; j < in.cols; j++) {
            sum += pow((in.data[i][j] - average[i]), 2);
            cout << "(" << in.data[i][j] << "-" << average[i] << ")^2";
            if (j != in.cols - 1) cout << "+";
            else cout << "=" << sum << "\\ [\\text{"<< in.unit << "}^2] \\\\" << endl;
        }
        output.push_back(k_student * sqrt(sum / (n * (n - 1))));
        cout << "&\\text{SEM} =" << k_student << "\\cdot \\sqrt{\\dfrac{" << sum << "}{" << n << "\\cdot" << n - 1 << "}} = " 
            << output.at(i) << "\\ [\\text{" << in.unit << "}] \\\\" << endl;
    }
    return output;
}

// Relative error of indirected measures
struct Term {
    int k;          // Коэффициент (степень)
    double dv;      // Абсолютная погрешность (delta v)
    double v;       // Значение величины (v)
};
void rel_err_of_indir_measur(const std::vector<Term>& terms) {
    if (terms.empty()) {
        std::cout << "Список слагаемых пуст." << std::endl;
        return;
    }

    double sum = 0.0;
    std::stringstream formula;

    formula << "sqrt(";

    for (size_t i = 0; i < terms.size(); i++) {
        // Проверка деления на ноль
        if (terms[i].v == 0) {
            std::cout << "Ошибка: деление на ноль (v = 0) в слагаемом " << i + 1 << std::endl;
            return;
        }

        // Вычисление значения под корнем: (k * dv / v)^2
        double term_val = (terms[i].k * terms[i].dv) / terms[i].v;
        sum += term_val * term_val;

        // Формирование строки для вывода формулы
        if (i > 0) formula << " + ";
        formula << "(" << terms[i].k << "\\cdot" << terms[i].dv << "/" << terms[i].v << ")^2";
    }

    formula << ") = ";

    double res = std::sqrt(sum);

    // Вывод формулы и результата
    std::cout << formula.str() << res << std::endl;
}

void lab1_11() {
    //DataMatrix Time(12, 3, "s");
    //Time.read_from_console();
    //vector<double> time_average = average_value_array(Time.data, Time.rows);
    //SEM(Time, time_average, 4.3027);

    Term L = {1, 0.0005, 0.353};
    Term T = { -2, 0.1217, 11.83 };
    vector<Term> terms = { L, T };

    rel_err_of_indir_measur(terms);
}

int main()
{
    lab1_11();
        /*
        vector<double> data_time1_1 = { 12.4, 12.2, 12.6 };
        vector<double> data_time1_2 = { 11.8, 12.1, 12.1 };
        vector<double> data_time1_3 = { 11.6, 11.6, 11.8 };
        vector<double> data_time1_4 = { 11.1, 11.3, 11.3 };
        vector<double> data_time1_5 = { 10.9, 10.9, 11.0 };
        vector<double> data_time1_6 = { 10.6, 10.7, 10.4 };
        vector<double> data_time2_1 = { 12.0, 12.3, 12.2 };
        vector<double> data_time2_2 = { 11.9, 11.9, 12.0 };
        vector<double> data_time2_3 = { 11.7, 11.7, 11.8 };
        vector<double> data_time2_4 = { 11.7, 11.5, 11.8 };
        vector<double> data_time2_5 = { 11.4, 11.5, 11.6 };
        vector<double> data_time2_6 = { 11.4, 11.5, 11.4 };
        */
    return 0;
}
