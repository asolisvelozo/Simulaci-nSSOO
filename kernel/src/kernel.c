#include <kernel.h>

char* IP_MEMORIA = NULL;
char* PUERTO_MEMORIA = NULL;
char* PUERTO_ESCUCHA_DISPATCH = NULL;
char* PUERTO_ESCUCHA_INTERRUPT = NULL;
char* PUERTO_ESCUCHA_IO = NULL;
char* ALGORITMO_PLANIFICACION = NULL;
char* ALGORITMO_INGRESO_A_READY=NULL;
int   ALFA=0;
int   ESTIMACION_INICIAL=0;
int   TIEMPO_SUSPENSION = 0;
char* LOG_LEVEL = NULL;

t_log* kernel_log ;


int fd_kernel_interrupt = 0;
int fd_kernel_dispatch = 0;
int socket_memoria;
pthread_t hilo_servidor;


int inicializar_kernel() {
    PCB* pcb1;
    inicializar_log();
	inicializar_config();
    planificador_largo_plazo(pcb1);

	return 0;
}

void inicializar_log(){

	kernel_log = log_create( "kernel.log", "LOGGER_KERNEL", 1, LOG_LEVEL_INFO);
	if(kernel_log == NULL){
		perror("Error al cargar el log");
		exit(EXIT_FAILURE);
	}
}



void inicializar_config(){

	t_config* kernel_config = config_create("kernel.config");
	
	if(kernel_config == NULL){
		perror("Error al cargar el config");
		exit(EXIT_FAILURE);
	}


     IP_MEMORIA = config_get_string_value(kernel_config,"IP_MEMORIA");
     PUERTO_MEMORIA = config_get_string_value(kernel_config,"PUERTO_MEMORIA");
	 PUERTO_ESCUCHA_DISPATCH = config_get_string_value(kernel_config,"PUERTO_ESCUCHA_DISPATCH");
	 PUERTO_ESCUCHA_INTERRUPT = config_get_string_value(kernel_config,"PUERTO_ESCUCHA_INTERRUPT");
   	 PUERTO_ESCUCHA_IO = config_get_string_value(kernel_config,"PUERTO_ESCUCHA_IO");
     ALGORITMO_PLANIFICACION = config_get_string_value(kernel_config,"ALGORITMO_PLANIFICACION");
     ALGORITMO_INGRESO_A_READY = config_get_string_value(kernel_config,"ALGORITMO_INGRESO_A_READY");
     ALFA = config_get_int_value(kernel_config,"ALFA");
     ESTIMACION_INICIAL = config_get_int_value(kernel_config,"ESTIMACION_INICIAL");        
     TIEMPO_SUSPENSION = config_get_int_value(kernel_config,"TIEMPO_SUSPENSION");    
     LOG_LEVEL = config_get_string_value(kernel_config,"LOG_LEVEL");


}

void* atender_dispositivos(void* fd_dispositivo_ptr) {

    int fd_dispositivo = *((int*)fd_dispositivo_ptr);  // convertís el puntero
    free(fd_dispositivo_ptr);  //  liberás la memoria dinámica
    
    t_list* lista;
    t_log* kernel_log = log_create("kernel.log", "KERNEL_LOG", 1, LOG_LEVEL_INFO);
    int cod_op = recibir_operacion(fd_dispositivo);
    switch (cod_op) {
        case MENSAJE:
            recibir_mensaje(fd_dispositivo, kernel_log);
            break;
        case PAQUETE:
             struct MyStructureMessage* recibido = recibir_struct(fd_dispositivo);

							if (recibido != NULL) {
								// Accede y manipula los campos del struct
								log_info(kernel_log, "Nombre recibido: %s", recibido->name);
								log_info(kernel_log, "Mensaje recibido: %s", recibido->message);


														if (strcmp(recibido->message, "ON") == 0)
														{
															//cpu_off = false;
															log_info(kernel_log, "CPU OK - Iniciando server");
														}
														
								// Enviar respuesta al cliente (si es necesario)
								//enviar_mensaje("Mensaje recibido correctamente", fd_dispositivo);

								// Libera la memoria del struct después de usarlo
								free(recibido->name);
								free(recibido->message);
								free(recibido);

                                // struct MyStructureMessage respuesta;

                                //     respuesta.name = "MEMORIA";
                                //     respuesta.message = "OK";

                                //     enviar_struct(&respuesta, fd_dispositivo);

                                    
								}

            break;
        case -1:
            //dificil que ocurra este caso
            log_error(kernel_log, "El cliente se desconectó. Terminando hilo.");
            break;
        default:
            log_warning(kernel_log, "Operación desconocida.");
            break;
    }

    // Cerrar la conexión y liberar los recursos asociados
    close(fd_dispositivo);
    log_info(kernel_log, "-- Fin Consulta - Mato hilo --");
    printf("fd --> %d \n",fd_dispositivo);

    return NULL;
}



void planificador_largo_plazo(PCB* pcb1){ //Función que simula el planificador de largo plazo
    char* estadoPid = malloc(20);
    char* leido;
    char* leerlista;
    char* mensaje;
    int cod_op;
    t_queue* new = queue_create(); //Creamos la cola de NEWS
    pcb1 = (PCB*)malloc(sizeof(PCB));  // Reservás memoria
    crearPCB(pcb1);                         // Inicializás el PCB
    log_info(kernel_log, "El planificador de largo plazo está frenado\n");
    log_info(kernel_log, "Presione ENTER para iniciar");
    leido= readline(">>");
    
    if(strcmp(leido, "")==0){
        socket_memoria = crear_conexion(IP_MEMORIA, PUERTO_MEMORIA);
        if(socket_memoria == -1) {
        log_error(kernel_log, "No se pudo conectar con Memoria");
        return;
        }else{
            log_info(kernel_log, "Conectado a memoria");
        }

        log_info(kernel_log, "Arranca el planificador");
        
        do{

            if(queue_is_empty(new)==1){  //Verificamos si la cola está vacía
            
                log_info(kernel_log, "La cola está vacia, agregamos el proceso a la cola");

                log_info(kernel_log,"LLegó el siguiente proceso: %d %d",pcb1->pid, pcb1->pc);

                queue_push (new, pcb1);

                sprintf(estadoPid, "%d %s", pcb1->pid, "NEW");

                list_add (pcb1->metricas_estado,estadoPid);

                //printf("Esta es el elemento 0 %s",leerlista );
                
                //list_get (pcb1->metricas_estado, 0);

                log_info(kernel_log, "Enviando solicitud a la memoria...");
                
                enviar_mensaje("¿Hay espacio para un proceso? RESPONDA si o no",socket_memoria);

                cod_op= recibir_operacion(socket_memoria);

                if(cod_op==MENSAJE){

                    mensaje= recibir_mensaje(socket_memoria,kernel_log);   
                    if(strcmp(mensaje, "si")==0){
                    
                    log_info(kernel_log,"Enviamos este proceso a READY");

                    planificador_corto_plazo(pcb1);
                     
                }else{
                    
                    log_warning(kernel_log, "Memoria respondió con un mensaje inesperado o error.");
                    if (mensaje != NULL) 
                        free(mensaje);

                }     

                }    
            }else if(strcmp(ALGORITMO_PLANIFICACION, "FIFO")==0){
                
                crearPCB(pcb1);                    
                log_info(kernel_log,"LLegó el siguiente proceso: %d %d",pcb1->pid, pcb1->pc);
                queue_push (new, pcb1);
                sprintf(estadoPid, "%d %s", pcb1->pid, "NEW");
                list_add (pcb1->metricas_estado,estadoPid);
                printf("Enviando solicitud a memoria...\n");
                enviar_mensaje("¿Hay espacio para un proceso? RESPONDA si o no",socket_memoria);

                cod_op= recibir_operacion(socket_memoria);

                if(cod_op==MENSAJE){

                    mensaje= recibir_mensaje(socket_memoria,kernel_log);   
                    if(strcmp(mensaje, "si")==0){
                    
                    log_info(kernel_log,"Enviamos este proceso a READY");

                    queue_pop (new);

                    planificador_corto_plazo(pcb1);
                     
                }else{
                    
                    log_warning(kernel_log, "Memoria respondió con un mensaje inesperado o error.");
                    if (mensaje != NULL) 
                        free(mensaje);
                }     

                }    
                //printf("Llega??");
            }else{
                printf("Proceso más chico primero");
            }
        }while(strcmp(mensaje, "si")==0);
        free(mensaje);


    }
            //close(socket_memoria);
            free(leido);
 
//Falta Finalizar los procesos. 
//Cuando dice que no hay espacio, el proceso entrante debe esperar a que termine uno. Esto falta 

}    


void planificador_corto_plazo(PCB* pcb1){
    
    char* estadoPid = malloc(20);
    if(strcmp(ALGORITMO_PLANIFICACION, "FIFO")==0){
        
        fifo(pcb1);
        sprintf(estadoPid, "%d %s", pcb1->pid, "READY");
        list_add (pcb1->metricas_estado,estadoPid);
        exec(pcb1);

        

    }else if(strcmp(ALGORITMO_PLANIFICACION, "SJF")){


    }
    


    
    
}

void fifo(PCB* pcb1){  



    log_info(kernel_log,"LLego el proceso a READY con PID: %d PC: %d", pcb1->pc, pcb1->pc);

    

}

void SJF_con_Desalojo(){  



}


void SJF_sin_Desalojo(){




}

void exec(PCB* pcb1){

    int fd_dispatch = iniciar_servidor(PUERTO_ESCUCHA_DISPATCH, kernel_log, "Conexión con el CPU DISPATCH"); //Conectando con CPU
    fd_kernel_dispatch = fd_dispatch;
    pthread_t thread_dispatch;
    pthread_create(&thread_dispatch, NULL, accept_clients_on_socket, &fd_dispatch);
    pthread_detach(thread_dispatch);
    enviar_mensaje(pcb1->pc, fd_kernel_dispatch);
    



}

void* handle_client_connection(void* arg) {
    client_connection_t* conn = (client_connection_t*)arg;
    
    log_info(kernel_log, "Atendiendo conexión - Dispatch FD: %d, Interrupt FD: %d", 
             conn->fd_dispatch, conn->fd_interrupt);
    
    atender_dispositivos(conn);
    
    free(conn);
    return NULL;
}

void* accept_clients_on_socket(void* socket_fd_ptr) {
    int socket_fd = *((int*)socket_fd_ptr);
    while (1) {
        log_info(kernel_log, "Esperando nuevo cliente en socket %d...", socket_fd);
        int client_fd = esperar_cliente(socket_fd, kernel_log, "NUEVA CONEXIÓN");
        
        client_connection_t* conn = malloc(sizeof(client_connection_t));
        if (socket_fd == fd_kernel_dispatch) {
            conn->fd_dispatch = client_fd;
            conn->fd_interrupt = -1; // Se completará cuando llegue por el otro socket
        } else {
            conn->fd_dispatch = -1;
            conn->fd_interrupt = client_fd;
        }
        
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client_connection, conn);
        pthread_detach(thread_id);
    }
    return NULL;
}