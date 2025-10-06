// Exercício 1 — “Hello World” Paralelo

#include <iostream>
#include <omp.h>

int main()
{


  // a) Crie uma região paralela com #pragma omp parallel.

  //    A função abaixo cria uma região paralela, criando um grupo de threads onde cada uma irá executar o código entre { }
  //    No nosso caso, estamos utilizando 4 threads com a função num_threads()

  #pragma omp parallel num_threads(4) // c) Configure o programa para rodar com 4 threads.
  {
    int thread_id = omp_get_thread_num();     // Pegando id único de cada thread (0-4)
    int thread_total = omp_get_num_threads(); // Pegando o total de threads que estamos utilizando (4)

    // b) Cada thread deve imprimir uma mensagem indicando seu número (omp_get_thread_num()) e o total de threads (omp_get_num_threads()).

    //    Aqui estou utilizando a função critical para ela proteger a escrita do std::cout fazendo com que as mensagens fiquem organizadas por thread.
    //    A região crítica faz com que apenas um processo seja executado por vez, evitando que uma mensagem passe por cima da outra no processo de runtime.
    #pragma omp critical
    std::cout << "ThreadId: " << thread_id << " Total de Threads: " << thread_total << std::endl;
  }

  return 0;
}