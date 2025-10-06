// Exercício 2 — Paralelizando um for simples

#include <iostream>
#include <omp.h>
#include <iomanip>
#include <vector>

int main()
{
  // a) Crie um vetor v de tamanho 100 e inicialize todos os elementos com o valor 1.
  const int VECTOR_SIZE = 100;
  std::vector<int> vector(VECTOR_SIZE, 1); // inicializando um vetor de tamanho VECTOR_SIZE, com valores 1.

  double T0 = omp_get_wtime(); // Tempo inicial do primeiro loop (sem paralelismo)
  int sum = 0; // variável para armazenar a soma dos itens

  // b) Escreva um loop sequencial que soma todos os elementos.
  for (int i = 0; i < VECTOR_SIZE; i++)
  {
    sum += vector[i];
  }

  std::cout << "Sum: " << sum << std::endl;
  double T1 = omp_get_wtime(); // Tempo final do primeiro loop (sem paralelismo)

  double t0 = omp_get_wtime(); // Tempo inicial do segundo loop (com paralelismo)
  int sum_2 = 0;

  // c) Refaça o loop com #pragma omp parallel for reduction(+:soma).
  //    Aqui temos uma área de paralelismo. 
  //    A função de reduction faz com que os diferentes resultados do paralelismo sejam somados ao final na varíavel sum_2
  //    O vetor é divido e somado paralelamente, e ao final é somado na variável a qual está definida na função de reduction.
  #pragma omp parallel for reduction(+:sum_2)
  for (int i = 0; i < VECTOR_SIZE; i++)
  {
    sum_2 += vector[i];
  }

  std::cout << "Sum_2: " << sum_2 << std::endl;
  double t1 = omp_get_wtime(); // Tempo final do segundo loop (com paralelismo)

  double total_time = T1 - T0; // Tempo total do primeiro loop (sem paralelismo)
  double total_time_2 = t1 - t0; // Tempo total do segundo loop (com paralelismo)

  std::cout << "Tempo Total: " << total_time << std::endl;
  std::cout << "Tempo Total (com reduction): " << total_time_2 << std::endl;

  return 0;
}

// d) Compare os resultados e explique por que a diretiva reduction é necessária.

/*

VECTOR_SIZE = 100

Tempo Total: 6.1858e-05
Tempo Total (com reduction): 0.00113024

Ao trabalhar com números pequenos, o for comum possui uma performance melhor. 
Isso se dá pelo motivo da organização do paralelismo levar um tempo, enquanto o for comum faz diretamente, levando menos tempo.
Porém, ao trabalhar com números maiores a melhor alternativa acaba sendo o paralelismo:

VECTOR_SIZE = 1000000000

Tempo Total: 2.46845
Tempo Total (com reduction): 0.704733

Como é possível notar acima, o tempo de execução com threads foi significativamente mais rápido.

*/