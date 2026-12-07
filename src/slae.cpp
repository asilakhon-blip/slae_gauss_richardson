#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstdlib>
#include <cmath>
#include "slae.h"

using namespace std;

bool read_int(int &value)
{
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    int c = cin.peek();
    if (c != '\n' && c != ' ' && c != '\t' && c != '\r' && c != EOF) {
        cin.ignore(10000, '\n');
        return false;
    }
    return true;
}

bool read_double(double &value)
{
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    int c = cin.peek();
    if (c != '\n' && c != ' ' && c != '\t' && c != '\r' && c != EOF) {
        cin.ignore(10000, '\n');
        return false;
    }
    return true;
}

int ask_int(const char *text, int min_value, int max_value)
{
    int value;
    while (true) {
        cout << text;
        if (read_int(value) && value >= min_value && value <= max_value)
            return value;
        if (cin.eof()) {
            cout << "\nInput is over\n";
            exit(1);
        }
        cout << "Wrong input, enter an integer from " << min_value << " to " << max_value << "\n";
    }
}

double ask_double(const char *text)
{
    double value;
    while (true) {
        cout << text;
        if (read_double(value))
            return value;
        if (cin.eof()) {
            cout << "\nInput is over\n";
            exit(1);
        }
        cout << "Wrong input, enter a number\n";
    }
}

void fill_keyboard(double *a, double *b, int n)
{
    int i, j;

    cout << "Enter matrix A, size " << n << " x " << n << ":\n";
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            while (!read_double(a[i * n + j])) {
                if (cin.eof()) {
                    cout << "\nInput is over\n";
                    exit(1);
                }
                cout << "Wrong number, enter a[" << i << "][" << j << "] again: ";
            }

    cout << "Enter vector b, size " << n << ":\n";
    for (i = 0; i < n; i++)
        while (!read_double(b[i])) {
            if (cin.eof()) {
                cout << "\nInput is over\n";
                exit(1);
            }
            cout << "Wrong number, enter b[" << i << "] again: ";
        }
}

int fill_file(const char *file_name, double *&a, double *&b, int &n)
{
    int i, c;
    ifstream file(file_name);

    if (!file.is_open())
        return -1;

    if (!(file >> n)) {
        if (file.eof())
            return -2;
        return -3;
    }
    c = file.peek();
    if (c != EOF && c != ' ' && c != '\n' && c != '\t' && c != '\r')
        return -3;
    if (n < 1 || n > max_size)
        return -4;

    a = new double[n * n];
    b = new double[n];

    for (i = 0; i < n * n; i++)
        if (!(file >> a[i])) {
            c = file.eof() ? -5 : -6;
            delete[] a;
            delete[] b;
            a = nullptr;
            b = nullptr;
            return c;
        }

    for (i = 0; i < n; i++)
        if (!(file >> b[i])) {
            c = file.eof() ? -5 : -6;
            delete[] a;
            delete[] b;
            a = nullptr;
            b = nullptr;
            return c;
        }

    return 0;
}

void make_exact_solution(double *a, double *b, double *x_exact, int n)
{
    int i, j;
    double sum;

    for (i = 0; i < n; i++)
        x_exact[i] = (i % 2 == 0) ? 1.0 : -1.0;

    for (i = 0; i < n; i++) {
        sum = 0;
        for (j = 0; j < n; j++)
            sum += a[i * n + j] * x_exact[j];
        b[i] = sum;
    }
}

void fill_random(double *a, double *b, double *x_exact, int n)
{
    int i;

    for (i = 0; i < n * n; i++)
        a[i] = (rand() % 2001 - 1000) / 100.0;

    make_exact_solution(a, b, x_exact, n);
}

void fill_formula(double *a, double *b, double *x_exact, int n)
{
    int i, j;

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            a[i * n + j] = 1.0 / (1 + i + j);

    make_exact_solution(a, b, x_exact, n);
}

void fill_symmetric(double *a, double *b, double *x_exact, int n)
{
    int i, j;
    double value, sum;

    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++) {
            value = (rand() % 2001 - 1000) / 1000.0;
            a[i * n + j] = value;
            a[j * n + i] = value;
        }

    for (i = 0; i < n; i++) {
        sum = 0;
        for (j = 0; j < n; j++)
            if (j != i)
                sum += abs_value(a[i * n + j]);
        a[i * n + i] = sum + 1 + rand() % 10;
    }

    make_exact_solution(a, b, x_exact, n);
}

int show_index(int p, int n, int k)
{
    if (k < n && p == k)
        return n - 1;
    return p;
}

int number_width(double max_value, bool &sci)
{
    int digits = 1;

    if (max_value >= 1e5) {
        sci = true;
        return 12;
    }
    sci = false;
    while (max_value >= 10) {
        max_value /= 10;
        digits++;
    }
    return digits + 7;
}

void print_number(double value, bool sci, int width)
{
    if (!sci && abs_value(value) < 5e-5)
        value = 0;
    if (value == 0)
        value = 0;

    if (sci)
        cout << scientific << setprecision(3);
    else
        cout << fixed << setprecision(4);
    cout << setw(width) << value;
}

void print_system(double *a, double *b, int n, int k)
{
    int p, q, i, shown, width_a, width_b;
    bool cut, sci_a, sci_b;
    double max_a = 0, max_b = 0;

    if (k >= n) {
        shown = n;
        cut = false;
    } else {
        shown = k + 1;
        cut = true;
    }

    for (p = 0; p < shown; p++) {
        i = show_index(p, n, k);
        for (q = 0; q < shown; q++)
            if (abs_value(a[i * n + show_index(q, n, k)]) > max_a)
                max_a = abs_value(a[i * n + show_index(q, n, k)]);
        if (abs_value(b[i]) > max_b)
            max_b = abs_value(b[i]);
    }

    width_a = number_width(max_a, sci_a);
    width_b = number_width(max_b, sci_b);

    cout << "\n" << setw((shown + (cut ? 1 : 0)) * width_a / 2 + 1) << "A"
         << setw((shown + (cut ? 1 : 0)) * width_a / 2 + 2 + width_b / 2) << "b" << "\n";

    for (p = 0; p < shown; p++) {
        if (cut && p == k) {
            for (q = 0; q <= shown; q++)
                cout << setw(width_a) << "...";
            cout << " |" << setw(width_b) << "..." << "\n";
        }
        i = show_index(p, n, k);
        for (q = 0; q < shown; q++) {
            if (cut && q == k)
                cout << setw(width_a) << "...";
            print_number(a[i * n + show_index(q, n, k)], sci_a, width_a);
        }
        cout << " |";
        print_number(b[i], sci_b, width_b);
        cout << "\n";
    }
}

void print_vector(double *v, int n, int k)
{
    int p, i, shown, width = 1, t = n - 1;
    double value;

    while (t >= 10) {
        t /= 10;
        width++;
    }

    shown = (k >= n) ? n : k + 1;

    for (p = 0; p < shown; p++) {
        if (k < n && p == k)
            cout << setw(width + 4) << "..." << "\n";
        i = show_index(p, n, k);
        value = v[i];
        if (value == 0)
            value = 0;
        cout << "  [" << setw(width) << i << "] " << scientific << setprecision(7) << setw(15) << value << "\n";
    }
}

void copy_array(double *from, double *to, int size)
{
    int i;
    for (i = 0; i < size; i++)
        to[i] = from[i];
}

double abs_value(double value)
{
    if (value < 0)
        return -value;
    return value;
}

double max_abs(double *v, int size)
{
    int i;
    double max_value = 0;

    for (i = 0; i < size; i++)
        if (abs_value(v[i]) > max_value)
            max_value = abs_value(v[i]);
    return max_value;
}

void swap_rows(double *a, double *b, int n, int row1, int row2)
{
    int j;
    double t;
    double *p1 = a + row1 * n;
    double *p2 = a + row2 * n;

    if (row1 == row2)
        return;
    for (j = 0; j < n; j++) {
        t = p1[j];
        p1[j] = p2[j];
        p2[j] = t;
    }
    t = b[row1];
    b[row1] = b[row2];
    b[row2] = t;
}

void swap_columns(double *a, int n, int col1, int col2)
{
    int i;
    double t;

    if (col1 == col2)
        return;
    for (i = 0; i < n; i++) {
        t = a[i * n + col1];
        a[i * n + col1] = a[i * n + col2];
        a[i * n + col2] = t;
    }
}

void eliminate(double *a, double *b, int n, int k)
{
    int i, j;
    double factor;
    double *row_k = a + k * n;
    double *row_i;

    for (i = k + 1; i < n; i++) {
        row_i = a + i * n;
        factor = row_i[k] / row_k[k];
        if (factor == 0)
            continue;
        row_i[k] = 0;
        for (j = k + 1; j < n; j++)
            row_i[j] -= factor * row_k[j];
        b[i] -= factor * b[k];
    }
}

void back_substitution(double *a, double *b, double *x, int n)
{
    int i, j;
    double sum;
    double *row_i;

    for (i = n - 1; i >= 0; i--) {
        row_i = a + i * n;
        sum = b[i];
        for (j = i + 1; j < n; j++)
            sum -= row_i[j] * x[j];
        x[i] = sum / row_i[i];
    }
}

void restore_order(double *y, int *order, double *x, int n)
{
    int i;
    for (i = 0; i < n; i++)
        x[order[i]] = y[i];
}

int gauss_no_pivot(double *a, double *b, double *x, int n)
{
    int k;
    double limit = zero_eps * n * max_abs(a, n * n);

    for (k = 0; k < n; k++) {
        if (abs_value(a[k * n + k]) <= limit)
            return zero_pivot;
        eliminate(a, b, n, k);
    }

    back_substitution(a, b, x, n);
    return ok;
}

int gauss_col_pivot(double *a, double *b, double *x, int n)
{
    int i, k, max_row;
    double max_value;
    double limit = zero_eps * n * max_abs(a, n * n);

    for (k = 0; k < n; k++) {
        max_row = k;
        max_value = abs_value(a[k * n + k]);
        for (i = k + 1; i < n; i++)
            if (abs_value(a[i * n + k]) > max_value) {
                max_value = abs_value(a[i * n + k]);
                max_row = i;
            }

        if (max_value <= limit)
            return zero_pivot;

        swap_rows(a, b, n, k, max_row);
        eliminate(a, b, n, k);
    }

    back_substitution(a, b, x, n);
    return ok;
}

int gauss_row_pivot(double *a, double *b, double *x, int n)
{
    int j, k, max_col, t;
    double max_value;
    double limit = zero_eps * n * max_abs(a, n * n);
    double *row_k;
    int *order = new int[n];
    double *y = new double[n];

    for (j = 0; j < n; j++)
        order[j] = j;

    for (k = 0; k < n; k++) {
        row_k = a + k * n;
        max_col = k;
        max_value = abs_value(row_k[k]);
        for (j = k + 1; j < n; j++)
            if (abs_value(row_k[j]) > max_value) {
                max_value = abs_value(row_k[j]);
                max_col = j;
            }

        if (max_value <= limit) {
            delete[] order;
            delete[] y;
            return zero_pivot;
        }

        swap_columns(a, n, k, max_col);
        t = order[k];
        order[k] = order[max_col];
        order[max_col] = t;
        eliminate(a, b, n, k);
    }

    back_substitution(a, b, y, n);
    restore_order(y, order, x, n);

    delete[] order;
    delete[] y;
    return ok;
}

int gauss_full_pivot(double *a, double *b, double *x, int n)
{
    int i, j, k, max_row, max_col, t;
    double max_value;
    double limit = zero_eps * n * max_abs(a, n * n);
    double *row_i;
    int *order = new int[n];
    double *y = new double[n];

    for (j = 0; j < n; j++)
        order[j] = j;

    for (k = 0; k < n; k++) {
        max_row = k;
        max_col = k;
        max_value = -1;
        for (i = k; i < n; i++) {
            row_i = a + i * n;
            for (j = k; j < n; j++)
                if (abs_value(row_i[j]) > max_value) {
                    max_value = abs_value(row_i[j]);
                    max_row = i;
                    max_col = j;
                }
        }

        if (max_value <= limit) {
            delete[] order;
            delete[] y;
            return zero_pivot;
        }

        swap_rows(a, b, n, k, max_row);
        swap_columns(a, n, k, max_col);
        t = order[k];
        order[k] = order[max_col];
        order[max_col] = t;
        eliminate(a, b, n, k);
    }

    back_substitution(a, b, y, n);
    restore_order(y, order, x, n);

    delete[] order;
    delete[] y;
    return ok;
}

int gauss_full_pivot_index(double *a, double *b, double *x, int n)
{
    int i, j, k, max_row, max_col, t, ri, rk;
    double max_value, factor, sum;
    double limit = zero_eps * n * max_abs(a, n * n);
    int *row_of = new int[n];
    int *col_of = new int[n];
    double *y = new double[n];
    double *a_sorted;
    double *b_sorted;

    for (i = 0; i < n; i++) {
        row_of[i] = i;
        col_of[i] = i;
    }

    for (k = 0; k < n; k++) {
        max_row = k;
        max_col = k;
        max_value = -1;
        for (i = k; i < n; i++) {
            ri = row_of[i] * n;
            for (j = k; j < n; j++)
                if (abs_value(a[ri + col_of[j]]) > max_value) {
                    max_value = abs_value(a[ri + col_of[j]]);
                    max_row = i;
                    max_col = j;
                }
        }

        if (max_value <= limit) {
            delete[] row_of;
            delete[] col_of;
            delete[] y;
            return zero_pivot;
        }

        t = row_of[k];
        row_of[k] = row_of[max_row];
        row_of[max_row] = t;
        t = col_of[k];
        col_of[k] = col_of[max_col];
        col_of[max_col] = t;

        rk = row_of[k] * n;
        for (i = k + 1; i < n; i++) {
            ri = row_of[i] * n;
            factor = a[ri + col_of[k]] / a[rk + col_of[k]];
            if (factor == 0)
                continue;
            a[ri + col_of[k]] = 0;
            for (j = k + 1; j < n; j++)
                a[ri + col_of[j]] -= factor * a[rk + col_of[j]];
            b[row_of[i]] -= factor * b[row_of[k]];
        }
    }

    for (i = n - 1; i >= 0; i--) {
        ri = row_of[i] * n;
        sum = b[row_of[i]];
        for (j = i + 1; j < n; j++)
            sum -= a[ri + col_of[j]] * y[j];
        y[i] = sum / a[ri + col_of[i]];
    }
    restore_order(y, col_of, x, n);

    a_sorted = new double[n * n];
    b_sorted = new double[n];
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            a_sorted[i * n + j] = a[row_of[i] * n + col_of[j]];
        b_sorted[i] = b[row_of[i]];
    }
    copy_array(a_sorted, a, n * n);
    copy_array(b_sorted, b, n);

    delete[] a_sorted;
    delete[] b_sorted;
    delete[] row_of;
    delete[] col_of;
    delete[] y;
    return ok;
}

int check_richardson(double *a, int n)
{
    int i, j;
    double limit = symmetric_eps * max_abs(a, n * n);

    for (i = 0; i < n; i++) {
        if (a[i * n + i] <= 0)
            return not_positive;
        for (j = i + 1; j < n; j++)
            if (abs_value(a[i * n + j] - a[j * n + i]) > limit)
                return not_symmetric;
    }
    return ok;
}

double max_eigenvalue(double *a, int n)
{
    int i, j, it;
    double sum, norm_z, lambda = 0, new_lambda;
    double *y = new double[n];
    double *z = new double[n];

    for (i = 0; i < n; i++)
        y[i] = 1.0 + (i % 7) / 10.0;
    norm_z = euclid_norm(y, n);
    for (i = 0; i < n; i++)
        y[i] /= norm_z;

    for (it = 0; it < 300; it++) {
        for (i = 0; i < n; i++) {
            sum = 0;
            for (j = 0; j < n; j++)
                sum += a[i * n + j] * y[j];
            z[i] = sum / a[i * n + i];
        }
        new_lambda = euclid_norm(z, n);
        if (new_lambda == 0)
            break;
        for (i = 0; i < n; i++)
            y[i] = z[i] / new_lambda;
        if (abs_value(new_lambda - lambda) < 1e-6 * new_lambda) {
            lambda = new_lambda;
            break;
        }
        lambda = new_lambda;
    }

    delete[] y;
    delete[] z;
    return lambda;
}

double min_eigenvalue(double *a, int n, double lambda_max)
{
    int i, j, it;
    double sum, norm_z, mu = 0, new_mu;
    double *y = new double[n];
    double *z = new double[n];

    for (i = 0; i < n; i++)
        y[i] = 1.0 + (i % 5) / 10.0;
    norm_z = euclid_norm(y, n);
    for (i = 0; i < n; i++)
        y[i] /= norm_z;

    for (it = 0; it < 300; it++) {
        for (i = 0; i < n; i++) {
            sum = 0;
            for (j = 0; j < n; j++)
                sum += a[i * n + j] * y[j];
            z[i] = lambda_max * y[i] - sum / a[i * n + i];
        }
        new_mu = euclid_norm(z, n);
        if (new_mu == 0)
            break;
        for (i = 0; i < n; i++)
            y[i] = z[i] / new_mu;
        if (abs_value(new_mu - mu) < 1e-6 * new_mu) {
            mu = new_mu;
            break;
        }
        mu = new_mu;
    }

    delete[] y;
    delete[] z;
    return lambda_max - mu;
}

double optimal_tau(double *a, int n, double &lambda_min, double &lambda_max)
{
    lambda_max = max_eigenvalue(a, n);
    lambda_min = min_eigenvalue(a, n, lambda_max);
    if (lambda_min <= 0 || lambda_max <= 0)
        return 0;
    return 2.0 / (lambda_min + lambda_max);
}

int richardson(double *a, double *b, double *x, int n, double tau, int max_iterations, int &iterations)
{
    int i, j;
    double sum, norm_r, norm_b;
    double *r = new double[n];

    for (i = 0; i < n; i++)
        x[i] = 0;
    iterations = 0;

    norm_b = euclid_norm(b, n);
    if (norm_b == 0) {
        delete[] r;
        return ok;
    }

    while (true) {
        for (i = 0; i < n; i++) {
            sum = 0;
            for (j = 0; j < n; j++)
                sum += a[i * n + j] * x[j];
            r[i] = b[i] - sum;
        }
        norm_r = euclid_norm(r, n);

        if (norm_r <= iter_eps * norm_b) {
            delete[] r;
            return ok;
        }
        if (!(norm_r < 1e10 * norm_b)) {
            delete[] r;
            return diverges;
        }
        if (iterations >= max_iterations) {
            delete[] r;
            return no_convergence;
        }

        for (i = 0; i < n; i++)
            x[i] += tau * r[i] / a[i * n + i];
        iterations++;
    }
}

void calc_residual(double *a, double *x, double *b, double *r, int n)
{
    int i, j;
    double sum;

    for (i = 0; i < n; i++) {
        sum = 0;
        for (j = 0; j < n; j++)
            sum += a[i * n + j] * x[j];
        r[i] = sum - b[i];
    }
}

void calc_error(double *x_exact, double *x, double *e, int n)
{
    int i;
    for (i = 0; i < n; i++)
        e[i] = x_exact[i] - x[i];
}

double euclid_norm(double *v, int n)
{
    int i;
    double sum = 0;

    for (i = 0; i < n; i++)
        sum += v[i] * v[i];
    return sqrt(sum);
}

double manhattan_norm(double *v, int n)
{
    int i;
    double sum = 0;

    for (i = 0; i < n; i++)
        sum += abs_value(v[i]);
    return sum;
}

double chebyshev_norm(double *v, int n)
{
    return max_abs(v, n);
}

double mean_abs_error(double *v, int n)
{
    return manhattan_norm(v, n) / n;
}
