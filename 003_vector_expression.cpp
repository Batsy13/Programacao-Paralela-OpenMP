// Exercício 3 — Expressão Vetorial
// Implemente a expressão: a[i] = x[i]^2 + y[i]^2 + z[i]^2 para vetores de tamanho 1.000.000.
#include <iostream>
#include <omp.h>
#include <vector>

int main()
{
  const int VECTOR_SIZE = 1000000; // Tamanho do vetor
  std::vector<int> a(VECTOR_SIZE, 0), x(VECTOR_SIZE, 1), y(VECTOR_SIZE, 2), z(VECTOR_SIZE, 3); // Variáveis inicializadas

  double T0 = omp_get_wtime();  // Tempo inicial do primeiro loop (sem paralelismo)

  // a) Faça a versão sequencial.
  for (int i = 0; i < VECTOR_SIZE; i++)
  {
    a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
  }

  double T1 = omp_get_wtime(); // Tempo final do primeiro loop (sem paralelismo)
  double total_time = T1 - T0; // Tempo total do primeiro loop (sem paralelismo)
  // c) Mostre o tempo total de execução em cada versão.
  std::cout << "Tempo Total: " << total_time << std::endl;

  double t0 = omp_get_wtime(); // Tempo inicial do segundo loop (com paralelismo)
  
// b) Paralelize com #pragma omp parallel for schedule(static).
//    Como funciona o schedule(static):
// As iterações são divididas em blocos de tamanho
// chunk_size e atribuídas às threads da equipe em sistema round-robin, em ordem de número de threads.
#pragma omp parallel for schedule(static)
  for (int i = 0; i < VECTOR_SIZE; i++)
  {
    a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
  }

  double t1 = omp_get_wtime();
  double total_time_2 = t1 - t0;
  // c) Mostre o tempo total de execução em cada versão.
  std::cout << "Tempo Total (paralelo): " << total_time_2 << std::endl;

  return 0;
}