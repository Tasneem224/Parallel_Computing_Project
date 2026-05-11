#include <mpi.h>
#include <vector>
using namespace std;
class Maltiplication
{
public:void MatrixMultiplucation(double* A, double* B, double* C,
    int rA, int rB, int cB,
    int rank, int size, MPI_Comm worker_comm, int strategy)
{

    if (strategy == 1) {
        //blockingMultiply(A, B, C, rA, rB, cB, rank, size,worker_comm);
    }
    else if (strategy == 2) {
        //nonBlockingMultiply(A, B, C, rA, rB, cB, rank, size, worker_comm);
    }
    else {
        collectiveMultiply(A, B, C, rA, rB, cB, rank, size, worker_comm);
    }
}
private:
   /* void blockingMultiply(double*, double*, double*, int, int, int, int, int, MPI_Comm);

    void nonBlockingMultiply(double*, double*, double*, int, int, int, int, int, MPI_Comm);*/

    void collectiveMultiply(double* A, double* B, double* C,
        int rA, int cA, int cB,
        int rank, int size, MPI_Comm comm)
    {
        
        int base = rA / size;
        int rem = rA % size;

        vector<int> sendcounts(size), displs(size);
        int offset = 0;
        for (int i = 0; i < size; i++) {
            int rows = base + (i < rem ? 1 : 0);
            sendcounts[i] = rows * cA;  
            displs[i] = offset;   
            offset += sendcounts[i];
        }

        int my_rows = base + (rank < rem ? 1 : 0);


        vector<double> local_A(my_rows * cA);
        MPI_Scatterv(
            A,                    
            sendcounts.data(),    
            displs.data(),        
            MPI_DOUBLE,
            local_A.data(),       
            my_rows * cA,         
            MPI_DOUBLE,
            0, comm
        );
        
        vector<double> local_B(cA * cB);
        if (rank == 0)
            local_B.assign(B, B + cA * cB);  
        MPI_Bcast(local_B.data(), cA * cB, MPI_DOUBLE, 0, comm);


        vector<double> local_C(my_rows * cB, 0.0);
        for (int i = 0; i < my_rows; i++)
            for (int j = 0; j < cB; j++)
                for (int k = 0; k < cA; k++)
                    local_C[i * cB + j] += local_A[i * cA + k] * local_B[k * cB + j];


        vector<int> gcounts(size), gdispls(size);
        offset = 0;
        for (int i = 0; i < size; i++) {
            gcounts[i] = (base + (i < rem ? 1 : 0)) * cB;
            gdispls[i] = offset;
            offset += gcounts[i];
        }
        MPI_Gatherv(
            local_C.data(), my_rows * cB, MPI_DOUBLE,  // كل process تبعت
            C, gcounts.data(), gdispls.data(),         // root يجمع في C
            MPI_DOUBLE, 0, comm
        );
    }
};



