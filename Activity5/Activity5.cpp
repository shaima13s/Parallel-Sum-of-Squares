#include <mpi.h>
#include <iostream>
using namespace std;

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size != 4) {
        if (rank == 0)
            cout << "Run with 4 processes!" << endl;

        MPI_Finalize();
        return 0;
    }

    int data[20];

    if (rank == 0) {
        cout << "Data: ";
        for (int i = 0; i < 20; i++) {
            data[i] = i + 1;   
            cout << data[i] << " ";
        }
        cout << endl;
    }

    int local_data[5];
    MPI_Scatter(data, 5, MPI_INT, local_data, 5, MPI_INT, 0, MPI_COMM_WORLD);

    int local_sum_squares = 0;

    for (int i = 0; i < 5; i++) {
        local_sum_squares += local_data[i] * local_data[i];
    }

    cout << "Process " << rank << " local sum of squares = "
        << local_sum_squares << endl;

    int global_sum_squares;

    MPI_Reduce(&local_sum_squares, &global_sum_squares,
        1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        cout << "Final Sum of Squares = " << global_sum_squares << endl;
    }

    MPI_Finalize();
    return 0;
}