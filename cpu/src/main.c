#include <utils/hello.h>
#include <cpu.h>


void *hilo_dispatch();

void *hilo_interrupt();


int main(int argc, char* argv[]) {
   

    if (identificar_cpu(argc, argv) != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }

    // Resto del código...
    printf("ID actual: %s\n", cpu_id);  // Acceso a la variable global



    inicializar_cpu();


    
    

    pthread_t t_dispatch , t_interrupt;

	pthread_create(&t_dispatch, NULL, hilo_dispatch, NULL);
	pthread_create(&t_interrupt, NULL, hilo_interrupt, NULL);
	
	pthread_detach(t_dispatch);
	pthread_detach(t_interrupt);
	
    log_info(cpu_log,"Conexiones a  KERNEL  \n Dispatach -> %i\n \n Interrupt -> %i\n", fd_cpu_kernel_dispatch , fd_cpu_kernel_interrupt);



	while(1) {
        sleep(1);
    }

    // enviamos identificadores del CPU_n

    free(cpu_id);
    return EXIT_SUCCESS;
}



void *hilo_dispatch(){

    fd_cpu_kernel_dispatch = crear_conexion(IP_KERNEL,PUERTO_KERNEL_DISPATCH);



    struct MyStructureMessage msg ;

    // 2. Solo asignamos el nombre (usamos strdup para copiar el string)
    msg.name = strdup(cpu_id);
    msg.message = "RQ - conectando CPU a Dispatch";  
    msg.messageType = CPU_INI_NAME;  // Valor por defecto


    enviar_struct(&msg,fd_cpu_kernel_dispatch);

    free(msg.name);
    free(msg.message);

    atender_dispatch_kernel(&fd_cpu_kernel_dispatch);

}

void *hilo_interrupt(){

    struct MyStructureMessage msg ;


    fd_cpu_kernel_interrupt = crear_conexion(IP_KERNEL,PUERTO_KERNEL_INTERRUPT);


    msg.name = strdup(cpu_id);
    msg.message = "RQ - conectando CPU a interrupt";  
    msg.messageType = CPU_INI_NAME;

    enviar_struct(&msg,fd_cpu_kernel_interrupt);


    atender_interrupt_kernel(&fd_cpu_kernel_interrupt);


    free(msg.name);
    free(msg.message);


}