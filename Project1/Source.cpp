#include <iostream>
#include <mpi.h>
#include <vector> 
#include <fstream> 
#include "readMatrix.h"
#include "Maltiplication.h"
using namespace std;
int main(int argc, char** argv) {


    MPI_Init(&argc, &argv);
    int rank, size;
    double* A = nullptr;
    double* B = nullptr;
    double* C = nullptr;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (rank == 0) {
        cout << ">>> Program Started Successfully! <<<" << endl;
    }
    int color = 0;
    MPI_Comm compute_comm;
    MPI_Comm_split(MPI_COMM_WORLD, color, rank, &compute_comm);
    int rA, cA, rB, cB, strategy;

    if (argc == 6) { 
        rA = atoi(argv[1]);
        cA = atoi(argv[2]);
        rB = atoi(argv[3]);
        cB = atoi(argv[4]);
        strategy = atoi(argv[5]);
    }
    else
    {
        if (rank == 0) printf("Usage: mpirun -np 4 ./program rA cA rB cB\n");
        MPI_Comm_free(&compute_comm);
        MPI_Finalize();
        return 0;
    }

    if (rank == 0) {
        LoadMatrix loader;
		A = loader.readMatrix("A.bin", rA, cA);
		B = loader.readMatrix("B.bin", rB, cB);
        if (cA != rB) {
            printf("Error: Matrix dimensions mismatch! Columns of A (%d) must equal Rows of B (%d).\n", cA, rB);
            MPI_Abort(MPI_COMM_WORLD, 1);

        }
        C = new double[rA * cB]();
         }

    if (rank != 0) {
        B = new double[rB * cB];
    }
    double t1 = MPI_Wtime();
    Maltiplication parallel_multiply;
    
parallel_multiply.MatrixMultiplucation(A, B, C, rA, rB, cB, rank, size, compute_comm, strategy);    double t2 = MPI_Wtime();
if (rank == 0) {
    cout << "------------------------------------" << endl;
    cout << "Multiplication Task Completed!" << endl;
    cout << "Execution Time: " << (t2 - t1) << " seconds" << endl;

    // طباعة عينة من الناتج للتأكد (أول عنصر في المصفوفة C)
    if (C != nullptr) {
        cout << "Sample Result C[0]: " << C[0] << endl;
        cout << "Sample Result C[last]: " << C[(rA * cB) - 1] << endl;
    }
    cout << "------------------------------------" << endl;

    // تنظيف الذاكرة للـ Root
    delete[] A;
    delete[] C;
}

// تنظيف الذاكرة للكل (B موجودة عند الكل)
delete[] B;
        MPI_Finalize();
        return 0;
}