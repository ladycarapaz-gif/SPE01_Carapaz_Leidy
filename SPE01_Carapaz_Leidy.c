#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
//Requisito 1 y 2: Variable global volatile sig_atomic_t 
volatile sig_atomic_t tiempo = 0;

// Pista de ayuda y Requisito 5: Funcion manejadora
void mi_manejador(int s){
  if(tiempo > 0){
  // Imprimir cuanto falta
  printf("Faltan %d segundos...\n", (int)tiempo);
  //Resta 1 al tiempo
  tiempo--;
  //Vuelve a armar la alarma para 1 segundo
  alarm(1);  
  } else {
    //Imprime BOOM y termina el programa
    printf("BOOM\n");
    exit(0);
    }
}

int main(int argc, char *argv[]){
  //Requisito 1: Validar argumentos por linea de comandos 
  if(argc != 2) {
    printf("Uso: %s <segundos>\n", argv[0]);
    return 1;
  }

  //Pista de ayuda: Convertir argumento de texto a entero con atoi()
  tiempo = atoi(argv[1]);
  if(tiempo < 0) {
  printf("Ingrese un numero valido mayor o igual a 0.\n");
  return 1; 
  }

  //Requisito 4: Registrar el manejador para SIGALRM
  signal(SIGALRM, mi_manejador); 
  
  //Paso sugerido 5: Primera llamada a alarm(1)
  alarm(1); 

  //Requisito 6 y Paso sugerido 6: Bucle con pause()
  while (1) {
  pause();
  }




  return 0; 

}
