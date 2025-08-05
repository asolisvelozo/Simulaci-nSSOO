
#include <kernel.h>
#include <stdio.h>

void *listen_server_dispatch();
void *listen_server_interrupt();

int main(int argc, char* argv[]) {
	
	//Inicializamos el modulo
	inicializar_kernel();

	fd_kernel_dispatch = iniciar_servidor(PUERTO_ESCUCHA_DISPATCH, kernel_log, "KERNEL- DISPATCH - ENCENDIDA");
	fd_kernel_interrupt = iniciar_servidor(PUERTO_ESCUCHA_INTERRUPT, kernel_log, "KERNEL - INTERRUPT - ENCENDIDA");



	pthread_t listen_sv_dispatch , listen_sv_interrupt;

	pthread_create(&listen_sv_dispatch, NULL, listen_server_dispatch, NULL);
	pthread_create(&listen_sv_interrupt, NULL, listen_server_interrupt, NULL);
	
	pthread_detach(listen_sv_dispatch);
	pthread_detach(listen_sv_interrupt);
	

	while(1) {
        sleep(1);
    }

	return EXIT_SUCCESS;

}

void iterator(char* value){
	log_info(kernel_log,"%s", value);
}


void *listen_server_dispatch(){

	pthread_t thread_id_dispatch;
	
	log_info(kernel_log, "SERVIDOR MULTIHILO ON - DISPATCH");


	// log_info(kernel_log, "Esperando al dispositivo en dis...");
	
	// STOP espera al cliente
	int fd_dispositivo_dispatch = esperar_cliente(fd_kernel_dispatch,kernel_log, "CPU CONECTADA EN DISPATCH");
	

		
	// printf("fd --> %d || thread_id --> %lu \n",fd_dispositivo_dispatch, (unsigned long)thread_id_dispatch);
	

	// Crear un nuevo hilo para manejar la comunicación con el cliente
		pthread_create(&thread_id_dispatch, NULL, atender_dispositivos, (void*)&fd_dispositivo_dispatch);
		pthread_detach(thread_id_dispatch);	



}



void *listen_server_interrupt(){

	pthread_t thread_id_interrupt;
	

	log_info(kernel_log, "SERVIDOR MULTIHILO ON - INTERRUPT");


		// log_info(kernel_log, "Esperando al dispositivo...");
		
		// STOP espera al cliente

		int fd_dispositivo_interrupt = esperar_cliente(fd_kernel_interrupt,kernel_log, "CPU CONECTADA EN INTERRUPT");	
	
			
		// printf("fd --> %d || thread_id --> %lu \n",fd_dispositivo_interrupt, (unsigned long)thread_id_interrupt);

		// Crear un nuevo hilo para manejar la comunicación con el cliente
			pthread_create(&thread_id_interrupt, NULL, atender_dispositivos, (void*)&fd_dispositivo_interrupt);
			pthread_detach(thread_id_interrupt);	


}




    