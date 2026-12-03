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

// МНК
vector<double> linear_regression(const vector<double>& x, const vector<double>& y) {
    double k, b;
    int n = x.size();
    double mean_x = 0, mean_y = 0;

    for (int i = 0; i < n; i++) {
        mean_x += x[i];
        mean_y += y[i];
    }
    mean_x /= n;
    mean_y /= n;

    double numerator = 0;
    double denominator = 0;

    for (int i = 0; i < n; i++) {
        numerator += (x[i] - mean_x) * (y[i] - mean_y);
        denominator += (x[i] - mean_x) * (x[i] - mean_x);
    }

    k = numerator / denominator;
    b = mean_y - k * mean_x;
    cout << "\\text{Уравнение прямой: } y = " << k << " \\cdot x + " << b << endl;
    vector<double> out = {k, b};
    return out;
}

// Функция возвращает стандартную погрешность наклона (S_a)
double standard_error_of_slope(const std::vector<double>& x, const std::vector<double>& y, double k_student) {
    size_t n = x.size();

    // Для вычисления нужно хотя бы 3 точки (чтобы n-2 > 0)
    if (n < 3) {
        std::cerr << "Ошибка: нужно минимум 3 точки!" << std::endl;
        return 0.0;
    }

    double mean_x = 0, mean_y = 0;
    for (size_t i = 0; i < n; ++i) {
        mean_x += x[i];
        mean_y += y[i];
    }
    mean_x /= n;
    mean_y /= n;

    double sum_xy_dev = 0; // Числитель для 'a'
    double sum_xx_dev = 0; // Знаменатель для 'a'

    for (size_t i = 0; i < n; ++i) {
        sum_xy_dev += (x[i] - mean_x) * (y[i] - mean_y);
        sum_xx_dev += (x[i] - mean_x) * (x[i] - mean_x);
    }

    // Защита от деления на ноль (если все x одинаковые)
    if (sum_xx_dev == 0) return 0.0;

    // 1. Находим коэффициенты прямой y = a*x + b
    double a = sum_xy_dev / sum_xx_dev;
    double b = mean_y - a * mean_x;

    // 2. Считаем сумму квадратов остатков (SS_res)
    double ss_res = 0;
    for (size_t i = 0; i < n; ++i) {
        double y_pred = a * x[i] + b; // Предсказанное значение
        double residual = y[i] - y_pred; // Остаток
        ss_res += residual * residual;
    }

    // 3. Вычисляем стандартную ошибку наклона
    double se_a = std::sqrt((ss_res / (n - 2.0)) / sum_xx_dev);

    cout << "\\Delta\\alpha=" << k_student * se_a << endl;
    return se_a;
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
    DataMatrix Time(12, 3, "s");
    Time.read_from_console();
    vector<double> time_average = average_value_array(Time.data, Time.rows);
    SEM(Time, time_average, 4.3027);

    Term L = {1, 0.0005, 0.353};
    Term T = { -2, 0.1217, 11.83 };
    vector<Term> terms = { L, T };

    rel_err_of_indir_measur(terms);
}

void lab1_14() {
    vector<double> length = {1.5, 2.385};
    double l_vibr = 1.021;
    vector<double> mass = {0.00684, 0.00391};
    vector<double> rho_l = { 1, 1 };
    for (int i = 0; i < rho_l.size(); i++) {
        rho_l[i] = mass.at(i) / length.at(i);
    }

    DataMatrix x_values(2, 5, "N");
    DataMatrix y_values(2, 5, "N");
    x_values.read_from_console();
    y_values.read_from_console();

    vector<double> lin1 = linear_regression(x_values.data[0], y_values.data[0]);
    vector<double> lin2 = linear_regression(x_values.data[1], y_values.data[1]);
    for (int i = 0; i < rho_l.size(); i++) {
        double alpha = 4 / (l_vibr * l_vibr * rho_l.at(i));
        cout << "\\alpha_{" << i + 1 << "}=\\frac{4}{l^2\\rho_{l"<< i+1 << "}}=" << alpha << endl;
    }

    double alpha1 = standard_error_of_slope(x_values.data[0], y_values.data[0], 1);
    double alpha2 = standard_error_of_slope(x_values.data[1], y_values.data[1], 1);

    Term A1 = { 1, alpha1, lin1[0]};
    Term A2 = { 1, alpha2, lin2[0] };
    Term L = { 2, 0.0005, 1.021 };
    vector<Term> terms1 = { A1, L };
    vector<Term> terms2 = { A2, L };

    rel_err_of_indir_measur(terms1);
    rel_err_of_indir_measur(terms2);

    DataMatrix oscillations(6, 5, "hz");
    oscillations.read_from_console();
    vector<double> nums = { 1, 2, 3, 4, 5 };
    vector<double> linf;
    for (int i = 0; i < 6; i++) {
        linf.push_back(linear_regression(nums, oscillations.data[i])[0]);
    }

    vector<double> xT = { 1.1784, 1.473, 1.7676, 2.0622, 2.3568, 2.6514 };
    vector<double> yu2 = { pow(28.09792, 2), pow(31.8552, 2), pow(34.65274, 2), pow(37.08272, 2), pow(39.4106, 2), pow(41.33008, 2) };
    linear_regression(xT, yu2);
    standard_error_of_slope(xT, yu2, 1);
}

int main()
{
    setlocale(LC_ALL, "");
    lab1_14();
    
    return 0;
}
