#include<iostream>
#include<memory>
#include<thread>
#include<vector>
#include<cstdlib>
#include<chrono>
#include<cmath>
#include<functional>
#include<immintrin.h>
#include"../P2/threadpool.cpp"

#define MATRIX_SIZE 4096
#define TILE_WIDTH 128
#define NUM_ITER 1
#define THREAD_NUM 16

// Global threadpool
threadpool threads(THREAD_NUM);


void matmul_ijk(const float* A,const float* B, float* C, size_t N){
    // C must be zeroed by caller
    for (size_t i = 0; i < N; i++){
        for (size_t j = 0; j < N; j++){
            for (size_t k = 0; k < N; k++){
                C[i*N+j] += A[i*N+k]*B[k*N+j];
            }            
        }
    }
}

void matmul_ikj(const float* A,const float* B, float* C, size_t N){
    // C must be zeroed by caller
    for (size_t i = 0; i < N; i++){
        for (size_t k = 0; k < N; k++){
            float aval = A[i*N+k];
            for (size_t j = 0; j < N; j++){
                C[i*N+j] += aval*B[k*N+j];
            }            
        }
    }
}

void matmul_tiled(const float* A,const float* B, float* C, size_t N){
    // C must be zeroed by caller
    // Tiling loop
    for (size_t i = 0; i < N; i+=TILE_WIDTH){
        for (size_t k = 0; k < N; k+=TILE_WIDTH){
            for (size_t j = 0; j < N; j+=TILE_WIDTH){
                // Individual loop

                size_t i_end = std::min<size_t>(TILE_WIDTH,(N-i));
                size_t k_end = std::min<size_t>(TILE_WIDTH,(N-k));
                size_t j_end = std::min<size_t>(TILE_WIDTH,(N-j));

                for (size_t ii = 0; ii < i_end; ii++){
                    for (size_t kk = 0; kk < k_end; kk++){
                        float aval = A[(i+ii)*N+(k+kk)];
                        for (size_t jj = 0; jj < j_end; jj++){
                            C[(i+ii)*N+(j+jj)] += aval*B[(k+kk)*N+(j+jj)];
                        }            
                    }
                }
                
            }            
        }
    }
}


void matmul_vectorized(const float* A,const float* B, float* C, size_t N){
    // C must be zeroed by caller
    // Tiling loop
    for (size_t i = 0; i < N; i+=TILE_WIDTH){
        for (size_t k = 0; k < N; k+=TILE_WIDTH){
            for (size_t j = 0; j < N; j+=TILE_WIDTH){
                // Individual loop

                size_t i_end = std::min<size_t>(TILE_WIDTH,(N-i));
                size_t k_end = std::min<size_t>(TILE_WIDTH,(N-k));
                size_t j_end = std::min<size_t>(TILE_WIDTH,(N-j));

                for (size_t ii = 0; ii < i_end; ii++){
                    for (size_t kk = 0; kk < k_end; kk++){
                        __m256 aval = _mm256_broadcast_ss(&A[(i+ii)*N+(k+kk)]);
                        size_t jj = 0;
                        for (; jj + 7 < j_end; jj+=8){
                            __m256 bval = _mm256_loadu_ps(&B[(k+kk)*N+(j+jj)]);
                            __m256 cval = _mm256_loadu_ps(&C[(i+ii)*N+(j+jj)]);
                            cval = _mm256_fmadd_ps(aval,bval,cval);
                            _mm256_storeu_ps(&C[(i+ii)*N+(j+jj)],cval);
                        }        
                        for (; jj < j_end; jj++){
                            C[(i+ii)*N+(j+jj)] += A[(i+ii)*N+(k+kk)]*B[(k+kk)*N+(j+jj)];
                        }     
                    }
                }
                
            }            
        }
    }
}

void matmul_vectorized_regblock(const float* A,const float* B, float* C, size_t N){
    // C must be zeroed by caller
    // Tiling loop
    for (size_t i = 0; i < N; i+=TILE_WIDTH){
        for (size_t k = 0; k < N; k+=TILE_WIDTH){
            for (size_t j = 0; j < N; j+=TILE_WIDTH){
                // Individual loop

                size_t i_end = std::min<size_t>(TILE_WIDTH,(N-i));
                size_t k_end = std::min<size_t>(TILE_WIDTH,(N-k));
                size_t j_end = std::min<size_t>(TILE_WIDTH,(N-j));

                for (size_t ii = 0; ii < i_end; ii++){
                    size_t jj = 0;
                    for (; jj+7 < j_end; jj+=8){
                        __m256 cval = _mm256_loadu_ps(&C[(i+ii)*N+(j+jj)]);
                        for (size_t kk = 0; kk < k_end; kk++){
                            __m256 aval = _mm256_broadcast_ss(&A[(i+ii)*N+(k+kk)]);
                            __m256 bval = _mm256_loadu_ps(&B[(k+kk)*N+(j+jj)]);
                            cval = _mm256_fmadd_ps(aval,bval,cval);
                        }
                        _mm256_storeu_ps(&C[(i+ii)*N+(j+jj)],cval);
                    }
                    for (; jj < j_end; jj++){
                        for (size_t kk = 0; kk < k_end; kk++){
                            C[(i+ii)*N+(j+jj)] += A[(i+ii)*N+(k+kk)]*B[(k+kk)*N+(j+jj)];
                        }
                    } 
                }
                
            }            
        }
    }
}

void multithread_helper(int i,const float* A,const float* B, float* C, size_t N){
    
    for (size_t k = 0; k < N; k+=TILE_WIDTH){
        for (size_t j = 0; j < N; j+=TILE_WIDTH){
            // Individual loop

            size_t i_end = std::min<size_t>(TILE_WIDTH,(N-i));
            size_t k_end = std::min<size_t>(TILE_WIDTH,(N-k));
            size_t j_end = std::min<size_t>(TILE_WIDTH,(N-j));

            for (size_t ii = 0; ii < i_end; ii++){
                for (size_t kk = 0; kk < k_end; kk++){
                    __m256 aval = _mm256_broadcast_ss(&A[(i+ii)*N+(k+kk)]);
                    size_t jj = 0;
                    for (; jj + 7 < j_end; jj+=8){
                        __m256 bval = _mm256_loadu_ps(&B[(k+kk)*N+(j+jj)]);
                        __m256 cval = _mm256_loadu_ps(&C[(i+ii)*N+(j+jj)]);
                        cval = _mm256_fmadd_ps(aval,bval,cval);
                        _mm256_storeu_ps(&C[(i+ii)*N+(j+jj)],cval);
                    }        
                    for (; jj < j_end; jj++){
                        C[(i+ii)*N+(j+jj)] += A[(i+ii)*N+(k+kk)]*B[(k+kk)*N+(j+jj)];
                    }     
                }
            }
            
        }            
    }
}

void matmul_multithreaded(const float* A,const float* B, float* C, size_t N){
    // C must be zeroed by caller
    // Tiling loop
    std::vector<std::future<void>> a;
    for (size_t i = 0; i < N; i+=TILE_WIDTH){

        a.push_back(threads.submit([i,A,B,C,N]{multithread_helper(i,A,B,C,N);}));
    }
    for(size_t i = 0; i < a.size(); i++){
        a[i].get();
    }
}

void fill_random(float * A, int N){
    for (int i = 0; i < N*N; i++) A[i] = static_cast<float>(rand())/RAND_MAX;
    // for (int i = 0; i < N*N; i++) A[i] = i;
}

void fill_zeros(float * A, int N){
    for (int i = 0; i < N*N; i++) A[i] = 0.0f;
}

void print_mtx(std::vector<float> * A){
    for (size_t i = 0; i < MATRIX_SIZE; i++){
        for (size_t j = 0; j < MATRIX_SIZE; j++){
            std::cout << A->at(i*MATRIX_SIZE+j) << " ";
        }       
        std::cout << "\n";
    }
}

bool matches(const float* ref, const float* C, size_t N, float tol){
    for (size_t i = 0; i < N; i++){
        for (size_t j = 0; j < N; j++){
            if(std::abs(ref[i*N+j]-C[i*N+j])>tol){
                return false;
            }
        }
    }
    return true;
}

void benchmark(
std::function<void(const float*, const float*, float*, size_t)> matmul_func,
const std::vector<float>& A,
const std::vector<float>& B,
std::vector<float>& C,
size_t N){
    auto duration = std::chrono::milliseconds(0);
    for (size_t i = 0; i < NUM_ITER; i++){
        fill_zeros(C.data(),N);
        auto start = std::chrono::steady_clock::now();
        matmul_func(A.data(),B.data(),C.data(),N);
        auto end = std::chrono::steady_clock::now();
        duration += std::chrono::duration_cast<std::chrono::milliseconds>(end-start);
        // std::cout << "iter: " << i << "\n";
    }
    duration /= NUM_ITER;
    std::cout << "matrix size: " << MATRIX_SIZE << "*" << MATRIX_SIZE << " took " << duration.count() << "ms \n";
}

int main(){
    std::vector<float> A(MATRIX_SIZE * MATRIX_SIZE, 0.0f);
    std::vector<float> B(MATRIX_SIZE * MATRIX_SIZE, 0.0f);
    std::vector<float> ref(MATRIX_SIZE * MATRIX_SIZE, 0.0f);
    std::vector<float> C(MATRIX_SIZE * MATRIX_SIZE, 0.0f);
    
    fill_random(A.data(),MATRIX_SIZE);
    fill_random(B.data(),MATRIX_SIZE);

    // benchmark(&matmul_ijk,A,B,ref,MATRIX_SIZE);

    // benchmark(&matmul_ikj,A,B,ref,MATRIX_SIZE);

    // benchmark(&matmul_tiled,A,B,ref,MATRIX_SIZE);
    
    // benchmark(&matmul_vectorized_regblock,A,B,ref,MATRIX_SIZE);
    
    // benchmark(&matmul_vectorized,A,B,ref,MATRIX_SIZE);

    benchmark(&matmul_multithreaded,A,B,C,MATRIX_SIZE);

    // std::cout << matches(ref.data(),C.data(),MATRIX_SIZE,0.00001f) << "\n";

    return 0;
}