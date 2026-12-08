# SPE01_Carapaz_Leidy

## Preguntas de Reflexión: 

1. ¿En qué momento exacto del reto su proceso pasó del estado Running a Asleep?
   
El proceso empieza en estado Running del int main(), donde verifica los argumentos
(argc y argv), configura la señal y activa alarm(1). Después entra al bucle while
y llega a la instrucción pause() donde pasa al estado Asleep durante un segundo
para no gastar el procesador. Al pasar ese segundo llega la alarma y el sistema
interrumpe esa pausa, ejecuta la función manejadora y, al terminar, el flujo
regresa al mismo bucle while(1) para volver a dormirse en pause() hasta que la
cuenta termine.
  
2. ¿Qué ocurre si elimina la línea alarm(1) de dentro de la función manejadora
¿Por qué sucede esto?

Si se elimina la línea alarm(1) dentro de la función manejadora  y se ingresó un
tiempo de 3 segundos se imprime "Faltan 3 segundos..." y el programa se queda
dormido indefinidamente porque alarm() solo se dispara una vez y nadie vuelve a
enviar una señal para despertarlo, ya que no está alarm(1) en la función
manejadora.

3. ¿Por qué cree que es necesario declarar la variable global como volatile?
   
Es necesario declarar la variable global como volatile porque se necesita evitar
que el compilador optimice guardando una copia fija y obligarlo a leer siempre su
valor real desde la memoria. Como el tiempo cambia de manera inesperada dentro de
la función manejadora y no dentro del flujo normal del main, sin volatile el
programa podría ignorar los cambios al restar los segundos y dejaría de funcionar
correctamente

4. ¿Qué diferencia fundamental existe entre usar sleep() y usar alarm() + pause()?
   
La diferencia fundamental es que sleep() detiene el flujo secuencial del programa
durante una cantidad fija de segundos y luego continúa en la siguiente línea como
si nada. En cambio, al usar alarm() + pause() duerme el proceso indefinidamente
hasta que el sistema operativo envía una interrupción de software (SIGALRM)
generada por alarm(), lo que despierta al programa para ejecutar, en nuestro caso
una función manejadora y permite repetir el proceso en un bucle.

## Conclusión 

En esta práctica aprendí a diferenciar y utilizar sleep(), alarm() y pause() en 
distintos ejercicios en c. A través de los tres pasos iniciales pude observar 
cómo se comporta un proceso al quedarse dormido y cómo responde ante una alarma  
cuando tiene o no un manejador de señales configurado. Finalmente, en 
el reto práctico del temporizador implementé la combinación de alarm(), pause() y 
signal() dentro de un bucle, lo que me permitió comprender cómo funcionan las 
interrupciones de forma asíncrona sin gastar procesador innecesariamente y notar 
la diferencia real frente al uso tradicional de sleep().   
