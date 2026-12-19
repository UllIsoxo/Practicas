#include <iostream>
#include <cuda_runtime.h>

// Kernel de CUDA: se ejecuta en la GPU
__global__ void sumaVectores(float *a, float *b, float *c, int n) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx < n) {
        c[idx] = a[idx] + b[idx];
    }
}

int main() {
    const int n = 1024;
    const int size = n * sizeof(float);

    // Arreglos en CPU
    float *h_a = new float[n];
    float *h_b = new float[n];
    float *h_c = new float[n];

    // Inicializa datos
    for (int i = 0; i < n; ++i) {
        h_a[i] = i;
        h_b[i] = i * 2;
    }

    // Arreglos en GPU
    float *d_a, *d_b, *d_c;
    cudaMalloc(&d_a, size);
    cudaMalloc(&d_b, size);
    cudaMalloc(&d_c, size);

    // Copia datos de CPU a GPU
    cudaMemcpy(d_a, h_a, size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, h_b, size, cudaMemcpyHostToDevice);

    // Lanza el kernel
    int blockSize = 256;
    int gridSize = (n + blockSize - 1) / blockSize;
    sumaVectores<<<gridSize, blockSize>>>(d_a, d_b, d_c, n);

    // Copia resultado de GPU a CPU
    cudaMemcpy(h_c, d_c, size, cudaMemcpyDeviceToHost);

    // Muestra los primeros resultados
    for (int i = 0; i < 10; ++i) {
        std::cout << h_a[i] << " + " << h_b[i] << " = " << h_c[i] << std::endl;
    }

    // Libera memoria
    delete[] h_a; delete[] h_b; delete[] h_c;
    cudaFree(d_a); cudaFree(d_b); cudaFree(d_c);

    return 0;
}   