// Exercício 4 — Medindo tempo por thread

#include <iostream>
#include <omp.h>
#include <vector>

int main()
{
  const int VECTOR_SIZE = 1000000; // Tamanho do vetor
  std::vector<int> a(VECTOR_SIZE, 0), x(VECTOR_SIZE, 1), y(VECTOR_SIZE, 2), z(VECTOR_SIZE, 3); // Variáveis inicializadas
  std::vector<double> thread_time(omp_get_max_threads(), 0.0); // Vetor para armazenar tempo gasto por thread

  int threads_used = 0; // variável para guardar threads utilizadas no processo.
  double T0 = omp_get_wtime();
  #pragma omp parallel
  {

    int thread_id = omp_get_thread_num();

    // Descobrir o número de threads que realmente foi utilizado
    // Single - específica que o bloco { } é executado apenas por uma thread do time (grupo)
    #pragma omp single
    {
      threads_used = omp_get_num_threads();
    }

    double t0 = omp_get_wtime();

    // Como funciona o schedule(static):
    // As iterações são divididas em blocos de tamanho
    // chunk_size e atribuídas às threads da equipe em sistema round-robin, em ordem de número de threads.
    #pragma omp for schedule(static)
    for (int i = 0; i < VECTOR_SIZE; i++)
    {
      a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
    }

    double t1 = omp_get_wtime();
    thread_time[thread_id] += (t1 - t0);
  }

  double T1 = omp_get_wtime();
  double total_time = T1 - T0;

  // a) Medir e exibir o tempo total de execução.
  std::cout << "Tempo Total: " << total_time << std::endl;
  
  // b) Medir e exibir o tempo gasto por cada thread.
  for (int t = 0; t < threads_used; t++){
    std::cout << "Thread " << t << ": " << thread_time[t] << std::endl;
  }
  
  // c) Mostrar quantas threads foram utilizadas no cálculo.
  std::cout << "Threads Usadas: " << threads_used << std::endl;

  return 0;
}