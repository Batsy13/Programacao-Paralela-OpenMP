// Exercício 5 — Escalonamento

#include <iostream>
#include <omp.h>
#include <vector>

int main()
{
  const int VECTOR_SIZE = 1000000;
  std::vector<int> a(VECTOR_SIZE, 0), x(VECTOR_SIZE, 1), y(VECTOR_SIZE, 2), z(VECTOR_SIZE, 3);
  std::vector<double> thread_time(omp_get_max_threads(), 0.0);
  std::vector<double> thread_time_2(omp_get_max_threads(), 0.0);

  int threads_used = 0;
  #pragma omp parallel num_threads(8)
  {
    
    int thread_id = omp_get_thread_num();
    
    #pragma omp single
    {
      threads_used = omp_get_num_threads();
    }
    
    
    // a) Execute com schedule(static) e schedule(dynamic, 1000).
    
    double T0 = omp_get_wtime();
    // Como funciona o schedule(static):
    // As iterações são divididas em blocos de tamanho
    // chunk_size e atribuídas às threads da equipe em sistema round-robin, em ordem de número de threads.
    #pragma omp for schedule(static)
    for (int i = 0; i < VECTOR_SIZE; i++)
    {
      a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
    }
    double T1 = omp_get_wtime();
    thread_time_2[thread_id] += (T1 - T0);
    
    double t0 = omp_get_wtime();
    // schedule(dynamic, 1000)
    // dynamic:
    // Cada thread executa um bloco de iterações
    // e então solicita outro bloco até que não reste mais nenhum
    // 1000: quantidade de iterações
    #pragma omp for schedule(dynamic, 1000)
    for (int i = 0; i < VECTOR_SIZE; i++)
    {
      a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
    }

    double t1 = omp_get_wtime();
    thread_time[thread_id] += (t1 - t0);
  }

  std::cout << "schedule(static)\n" << std::endl;
  
  for (int t = 0; t < threads_used; t++){
    std::cout << "Thread " << t << ": " << thread_time[t] << std::endl;
  }

  std::cout << "\nschedule(dynamic, 1000)\n" << std::endl;

  for (int t = 0; t < threads_used; t++){
    std::cout << "Thread " << t << ": " << thread_time_2[t] << std::endl;
  }
  
  std::cout << "\nThreads Usadas: " << threads_used << std::endl;
  
  return 0;
}

// b) Compare os tempos em diferentes quantidades de threads (2, 4, 8).

/*

No geral, a static foi considerada mais adequada para esta tarefa. Tendo em vista que seu tempo foi melhor.

-------------------------------------------

schedule(static)

Thread 0: 0.0062431
Thread 1: 0.0062441

schedule(dynamic, 1000)

Thread 0: 0.0066389
Thread 1: 0.0066396

Threads Usadas: 2

-------------------------------------------

schedule(static)

Thread 0: 0.005019
Thread 1: 0.0050199
Thread 2: 0.0050433
Thread 3: 0.0050999

schedule(dynamic, 1000)

Thread 0: 0.0070081
Thread 1: 0.0070076
Thread 2: 0.0069843
Thread 3: 0.0069319

Threads Usadas: 4

-------------------------------------------

schedule(static)

Thread 0: 0.00321815
Thread 1: 0.00321815
Thread 2: 0.00321685
Thread 3: 0.00321793
Thread 4: 0.00321815
Thread 5: 0.0032201
Thread 6: 0.00321815
Thread 7: 0.00321804

schedule(dynamic, 1000)

Thread 0: 0.00376263
Thread 1: 0.00376307
Thread 2: 0.0037167
Thread 3: 0.00376274
Thread 4: 0.00376296
Thread 5: 0.00376318
Thread 6: 0.00376296
Thread 7: 0.00376242

Threads Usadas: 8

*/

// c) Explique em quais situações static e dynamic são mais adequados.

/*

schedule(static):

É mais adequado para laços onde cada iteração leva aproximadamente o mesmo tempo para ser executada. 
A divisão do trabalho é feita previamente e de forma equilibrada, minimizando o overhead
É ideal para operações matemáticas uniformes em vetores, como no exemplo.


schedule(dynamic):

É preferível quando o custo computacional das iterações varia significativamente ou é imprevisível.
Threads que terminam suas tarefas mais cedo podem requisitar novas iterações.
Isso previne que threads fiquem ociosas, melhorando o tempo, apesar de possuir um overhead maior.

*/