#ifndef SLAE_H
#define SLAE_H

const int max_size = 5000;
const int max_iterations_limit = 1000000;
const double zero_eps = 1e-14;
const double iter_eps = 1e-10;
const double symmetric_eps = 1e-12;

const int ok = 0;
const int zero_pivot = -1;
const int not_symmetric = -2;
const int not_positive = -3;
const int diverges = -4;
const int no_convergence = -5;

bool read_int(int &value);
bool read_double(double &value);
int ask_int(const char *text, int min_value, int max_value);
double ask_double(const char *text);

void fill_keyboard(double *a, double *b, int n);
int fill_file(const char *file_name, double *&a, double *&b, int &n);
void fill_random(double *a, double *b, double *x_exact, int n);
void fill_formula(double *a, double *b, double *x_exact, int n);
void fill_symmetric(double *a, double *b, double *x_exact, int n);
void make_exact_solution(double *a, double *b, double *x_exact, int n);

int show_index(int p, int n, int k);
int number_width(double max_value, bool &sci);
void print_number(double value, bool sci, int width);
void print_system(double *a, double *b, int n, int k);
void print_vector(double *v, int n, int k);

void copy_array(double *from, double *to, int size);
double abs_value(double value);
double max_abs(double *v, int size);

void swap_rows(double *a, double *b, int n, int row1, int row2);
void swap_columns(double *a, int n, int col1, int col2);
void eliminate(double *a, double *b, int n, int k);
void back_substitution(double *a, double *b, double *x, int n);
void restore_order(double *y, int *order, double *x, int n);

int gauss_no_pivot(double *a, double *b, double *x, int n);
int gauss_col_pivot(double *a, double *b, double *x, int n);
int gauss_row_pivot(double *a, double *b, double *x, int n);
int gauss_full_pivot(double *a, double *b, double *x, int n);
int gauss_full_pivot_index(double *a, double *b, double *x, int n);

int check_richardson(double *a, int n);
double max_eigenvalue(double *a, int n);
double min_eigenvalue(double *a, int n, double lambda_max);
double optimal_tau(double *a, int n, double &lambda_min, double &lambda_max);
int richardson(double *a, double *b, double *x, int n, double tau, int max_iterations, int &iterations);

void calc_residual(double *a, double *x, double *b, double *r, int n);
void calc_error(double *x_exact, double *x, double *e, int n);
double euclid_norm(double *v, int n);
double manhattan_norm(double *v, int n);
double chebyshev_norm(double *v, int n);
double mean_abs_error(double *v, int n);

#endif
