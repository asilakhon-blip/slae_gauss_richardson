#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <ctime>
#include "slae.h"

using namespace std;

const int method_count = 6;
const char *method_names[method_count] = {
    "Gauss without pivoting",
    "Gauss, pivoting by column",
    "Gauss, pivoting by row",
    "Gauss, pivoting by whole matrix",
    "Gauss, whole matrix (index arrays)",
    "Richardson with preconditioner"
};

int create_system(double *&a, double *&b, double *&x_exact, int &n);
void print_file_error(int code);
void print_method_error(int code);
int run_gauss(int method, double *a, double *b, double *x, int n);
void print_results(double *a0, double *b0, double *x, double *x_exact, int n, int k);
void solve_gauss(int method, double *a0, double *b0, double *x_exact, int n, int k);
void solve_richardson(double *a0, double *b0, double *x_exact, int n, int k);
void compare_methods(double *a0, double *b0, double *x_exact, int n, int k);

int main()
{
    int n, k, choice;
    double *a = nullptr, *b = nullptr, *x_exact = nullptr;

    srand(time(0));

    cout << "Solving the system of linear equations Ax = b\n\n";

    if (create_system(a, b, x_exact, n) != 0)
        return 0;

    k = ask_int("\nEnter the size of matrix display: ", 1, n);
    print_system(a, b, n, k);

    while (true) {
        cout << "\nSelect the method:\n";
        cout << "1 - Gauss without pivoting\n";
        cout << "2 - Gauss with pivoting by column\n";
        cout << "3 - Gauss with pivoting by row\n";
        cout << "4 - Gauss with pivoting by whole matrix\n";
        cout << "5 - Gauss with pivoting by whole matrix (index arrays, no swaps)\n";
        cout << "6 - Richardson method with preconditioner\n";
        cout << "7 - Compare all methods\n";
        cout << "8 - Change display size\n";
        cout << "0 - Exit\n";
        choice = ask_int("Your choice: ", 0, 8);

        if (choice == 0)
            break;
        if (choice >= 1 && choice <= 5)
            solve_gauss(choice, a, b, x_exact, n, k);
        if (choice == 6)
            solve_richardson(a, b, x_exact, n, k);
        if (choice == 7)
            compare_methods(a, b, x_exact, n, k);
        if (choice == 8) {
            k = ask_int("Enter the size of matrix display: ", 1, n);
            print_system(a, b, n, k);
        }
    }

    delete[] a;
    delete[] b;
    delete[] x_exact;
    return 0;
}

int create_system(double *&a, double *&b, double *&x_exact, int &n)
{
    int type, code;
    string file_name;

    cout << "Select how to fill the system:\n";
    cout << "1 - keyboard\n";
    cout << "2 - file\n";
    cout << "3 - random matrix (known solution)\n";
    cout << "4 - formula a[i][j] = 1 / (1 + i + j) (known solution)\n";
    cout << "5 - random symmetric matrix with diagonal dominance (known solution)\n";
    cout << "0 - exit\n";
    type = ask_int("Your choice: ", 0, 5);

    if (type == 0)
        return -1;

    if (type == 2) {
        while (true) {
            cout << "Enter file name (for example data/input_4x4.txt): ";
            if (!(cin >> file_name)) {
                cout << "\nInput is over\n";
                return -1;
            }
            code = fill_file(file_name.c_str(), a, b, n);
            if (code == 0)
                return 0;
            print_file_error(code);
            if (ask_int("1 - try another file, 0 - exit: ", 0, 1) == 0)
                return -1;
        }
    }

    n = ask_int("Enter the size of the system n: ", 1, max_size);
    a = new double[n * n];
    b = new double[n];

    if (type == 1) {
        fill_keyboard(a, b, n);
        return 0;
    }

    x_exact = new double[n];
    if (type == 3)
        fill_random(a, b, x_exact, n);
    if (type == 4)
        fill_formula(a, b, x_exact, n);
    if (type == 5)
        fill_symmetric(a, b, x_exact, n);
    return 0;
}

void print_file_error(int code)
{
    switch (code) {
    case -1:
        cout << "Error: can't open the file\n";
        break;
    case -2:
        cout << "Error: the file is empty\n";
        break;
    case -3:
        cout << "Error: the size of the system in the file is not an integer\n";
        break;
    case -4:
        cout << "Error: the size of the system must be from 1 to " << max_size << "\n";
        break;
    case -5:
        cout << "Error: not enough numbers in the file\n";
        break;
    case -6:
        cout << "Error: the file contains a wrong symbol instead of a number\n";
        break;
    }
}

void print_method_error(int code)
{
    switch (code) {
    case zero_pivot:
        cout << "\nError: the pivot element is zero or too close to zero.\n";
        cout << "The matrix is degenerate or this method can't be used, try a method with pivoting.\n";
        break;
    case not_symmetric:
        cout << "\nError: the matrix is not symmetric.\n";
        cout << "Richardson method works only for symmetric positive definite matrices.\n";
        break;
    case not_positive:
        cout << "\nError: the matrix is not positive definite.\n";
        cout << "Richardson method works only for symmetric positive definite matrices.\n";
        break;
    case diverges:
        cout << "\nError: the iterations diverge, the parameter tau is too big.\n";
        break;
    case no_convergence:
        cout << "\nThe required accuracy was not reached in the given number of iterations.\n";
        break;
    }
}

int run_gauss(int method, double *a, double *b, double *x, int n)
{
    switch (method) {
    case 1:
        return gauss_no_pivot(a, b, x, n);
    case 2:
        return gauss_col_pivot(a, b, x, n);
    case 3:
        return gauss_row_pivot(a, b, x, n);
    case 4:
        return gauss_full_pivot(a, b, x, n);
    default:
        return gauss_full_pivot_index(a, b, x, n);
    }
}

void print_results(double *a0, double *b0, double *x, double *x_exact, int n, int k)
{
    double *r = new double[n];

    cout << "\nAnswer x:\n";
    print_vector(x, n, k);

    calc_residual(a0, x, b0, r, n);
    cout << "\nResidual r = Ax - b:\n";
    print_vector(r, n, k);

    cout << scientific << setprecision(7);
    cout << "\nEuclidean norm:      " << euclid_norm(r, n) << "\n";
    cout << "Manhattan norm:      " << manhattan_norm(r, n) << "\n";
    cout << "Chebyshev norm:      " << chebyshev_norm(r, n) << "\n";
    cout << "Mean absolute error: " << mean_abs_error(r, n) << "\n";

    if (x_exact != nullptr) {
        calc_error(x_exact, x, r, n);
        cout << "\nError e = x_exact - x:\n";
        print_vector(r, n, k);
        cout << scientific << setprecision(7);
        cout << "\nEuclidean norm of error: " << euclid_norm(r, n) << "\n";
        cout << "Chebyshev norm of error: " << chebyshev_norm(r, n) << "\n";
    }

    delete[] r;
}

void solve_gauss(int method, double *a0, double *b0, double *x_exact, int n, int k)
{
    int result;
    clock_t start;
    double time_sec;
    double *a = new double[n * n];
    double *b = new double[n];
    double *x = new double[n];

    copy_array(a0, a, n * n);
    copy_array(b0, b, n);

    start = clock();
    result = run_gauss(method, a, b, x, n);
    time_sec = (double)(clock() - start) / CLOCKS_PER_SEC;

    cout << "\n===== " << method_names[method - 1] << " =====\n";

    if (result != ok) {
        print_method_error(result);
    } else {
        cout << "\nMatrix after the method:";
        print_system(a, b, n, k);
        print_results(a0, b0, x, x_exact, n, k);
    }

    cout << "\nElapsed time: " << fixed << setprecision(6) << time_sec << " seconds\n";

    delete[] a;
    delete[] b;
    delete[] x;
}

void solve_richardson(double *a0, double *b0, double *x_exact, int n, int k)
{
    int result, tau_type, max_iterations, iterations;
    double tau, lambda_min, lambda_max, time_tau = 0, time_sec;
    clock_t start;
    double *x;

    cout << "\n===== " << method_names[5] << " =====\n";

    result = check_richardson(a0, n);
    if (result != ok) {
        print_method_error(result);
        return;
    }

    cout << "1 - optimal tau = 2 / (lambda_min + lambda_max)\n";
    cout << "2 - enter tau manually\n";
    tau_type = ask_int("Your choice: ", 1, 2);

    if (tau_type == 1) {
        start = clock();
        tau = optimal_tau(a0, n, lambda_min, lambda_max);
        time_tau = (double)(clock() - start) / CLOCKS_PER_SEC;
        cout << scientific << setprecision(7);
        cout << "lambda_min = " << lambda_min << "\n";
        cout << "lambda_max = " << lambda_max << "\n";
        if (tau <= 0) {
            print_method_error(not_positive);
            return;
        }
        cout << "tau = " << tau << "\n";
    } else {
        tau = ask_double("Enter tau: ");
        while (tau <= 0) {
            cout << "tau must be positive\n";
            tau = ask_double("Enter tau: ");
        }
    }

    max_iterations = ask_int("Enter the maximum number of iterations: ", 1, max_iterations_limit);

    x = new double[n];
    start = clock();
    result = richardson(a0, b0, x, n, tau, max_iterations, iterations);
    time_sec = (double)(clock() - start) / CLOCKS_PER_SEC;

    print_method_error(result);
    cout << "\nNumber of iterations: " << iterations << "\n";
    if (result == ok || result == no_convergence)
        print_results(a0, b0, x, x_exact, n, k);

    if (tau_type == 1)
        cout << "\nTime of finding tau: " << fixed << setprecision(6) << time_tau << " seconds\n";
    cout << "Elapsed time: " << fixed << setprecision(6) << time_sec << " seconds\n";

    delete[] x;
}

void compare_methods(double *a0, double *b0, double *x_exact, int n, int k)
{
    int m, p, i, shown, iterations = 0, max_iterations;
    double tau = 0, lambda_min, lambda_max;
    clock_t start;
    int result[method_count];
    double time_sec[method_count];
    double *x[method_count];
    double *r[method_count];
    double *a = new double[n * n];
    double *b = new double[n];
    double *e = new double[n];

    max_iterations = ask_int("Maximum number of iterations for Richardson: ", 1, max_iterations_limit);

    for (m = 0; m < method_count; m++) {
        x[m] = new double[n];
        r[m] = new double[n];
        copy_array(a0, a, n * n);
        copy_array(b0, b, n);

        start = clock();
        if (m < 5) {
            result[m] = run_gauss(m + 1, a, b, x[m], n);
        } else {
            result[m] = check_richardson(a0, n);
            if (result[m] == ok) {
                tau = optimal_tau(a0, n, lambda_min, lambda_max);
                if (tau <= 0)
                    result[m] = not_positive;
                else
                    result[m] = richardson(a0, b0, x[m], n, tau, max_iterations, iterations);
            }
        }
        time_sec[m] = (double)(clock() - start) / CLOCKS_PER_SEC;

        if (result[m] == ok || (m == 5 && result[m] == no_convergence))
            calc_residual(a0, x[m], b0, r[m], n);
    }

    shown = (k >= n) ? n : k + 1;

    cout << "\n===== Comparison of methods, n = " << n << " =====\n";
    cout << "\nAnswer x (column = method number):\n";
    cout << setw(8) << "i";
    for (m = 0; m < method_count; m++)
        cout << setw(16) << m + 1;
    cout << "\n";
    for (p = 0; p < shown; p++) {
        if (k < n && p == k)
            cout << setw(8) << "..." << "\n";
        i = show_index(p, n, k);
        cout << setw(8) << i;
        for (m = 0; m < method_count; m++) {
            if (result[m] == ok || (m == 5 && result[m] == no_convergence))
                cout << scientific << setprecision(7) << setw(16) << x[m][i];
            else
                cout << setw(16) << "-";
        }
        cout << "\n";
    }

    cout << "\nResidual r = Ax - b (column = method number):\n";
    cout << setw(8) << "i";
    for (m = 0; m < method_count; m++)
        cout << setw(16) << m + 1;
    cout << "\n";
    for (p = 0; p < shown; p++) {
        if (k < n && p == k)
            cout << setw(8) << "..." << "\n";
        i = show_index(p, n, k);
        cout << setw(8) << i;
        for (m = 0; m < method_count; m++) {
            if (result[m] == ok || (m == 5 && result[m] == no_convergence))
                cout << scientific << setprecision(7) << setw(16) << r[m][i];
            else
                cout << setw(16) << "-";
        }
        cout << "\n";
    }

    cout << "\n" << left << setw(40) << "Method" << right << setw(12) << "Euclid" << setw(12) << "Manhattan"
         << setw(12) << "Chebyshev" << setw(12) << "Mean";
    if (x_exact != nullptr)
        cout << setw(12) << "Error";
    cout << setw(12) << "Time, s" << "\n";

    for (m = 0; m < method_count; m++) {
        cout << m + 1 << ". " << left << setw(37) << method_names[m] << right;
        if (result[m] == ok || (m == 5 && result[m] == no_convergence)) {
            cout << scientific << setprecision(3) << setw(12) << euclid_norm(r[m], n)
                 << setw(12) << manhattan_norm(r[m], n) << setw(12) << chebyshev_norm(r[m], n)
                 << setw(12) << mean_abs_error(r[m], n);
            if (x_exact != nullptr) {
                calc_error(x_exact, x[m], e, n);
                cout << setw(12) << chebyshev_norm(e, n);
            }
        } else {
            cout << setw(x_exact != nullptr ? 60 : 48);
            if (result[m] == zero_pivot)
                cout << "zero pivot";
            else if (result[m] == diverges)
                cout << "diverges";
            else if (result[m] == not_symmetric)
                cout << "not symmetric";
            else
                cout << "not positive definite";
        }
        cout << fixed << setprecision(6) << setw(12) << time_sec[m] << "\n";
    }

    if (result[5] == ok || result[5] == no_convergence) {
        cout << "\nRichardson: tau = " << scientific << setprecision(7) << tau << ", iterations = " << iterations;
        if (result[5] == no_convergence)
            cout << " (accuracy not reached)";
        cout << "\n";
    }

    for (m = 0; m < method_count; m++) {
        delete[] x[m];
        delete[] r[m];
    }
    delete[] a;
    delete[] b;
    delete[] e;
}
