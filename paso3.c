#include <stdio.h>

#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t tiempo=0; 
void mi_manejador(int s){
if(tiempo>0){
printf("Faltan %d segundos  \n", tiempo); 
tiempo--; 
alarm(1); 
}else{
printf("Boom\n"); 
exit(0); 

}

}
// Esta función se ejecutará automáticamente cuando llegue la alarma
void despertador(int num_senal) {
printf("RIIING. Senal recibida: %d\n", num_senal);
}
int main() {
signal(SIGALRM, despertador); // Conectamos la alarma a nuestra función

printf("1. Entrando en estado Dormido ... \n");
alarm(3);
pause();

printf("2. El pause() ha terminado. Saliendo del programa.\n");
return 0;

}
