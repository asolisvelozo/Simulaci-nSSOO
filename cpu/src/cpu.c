#include <cpu.h>

char* IP_MEMORIA = NULL;
char* PUERTO_MEMORIA = NULL;
char* IP_KERNEL = NULL;
char* PUERTO_KERNEL_DISPATCH = NULL;
char* PUERTO_KERNEL_INTERRUPT = NULL;
int ENTRADAS_TLB = 0;
char* REEMPLAZO_TLB = NULL;
int ENTRADAS_CACHE = 0;
char* REEMPLAZO_CACHE = NULL;
int RETARDO_CACHE = 0;
char* LOG_LEVEL = NULL;

t_log* cpu_log ;

char* cpu_id = NULL;

 int fd_cpu_kernel_interrupt = 0;
 int fd_cpu_kernel_dispatch = 0;


int inicializar_cpu() {

	inicializar_log();

	inicializar_config();
	
	
	return 0;
}

void inicializar_log(){

	cpu_log = log_create( "cpu.log", "LOGGER_CPU", 1, LOG_LEVEL_INFO);
	if(cpu_log == NULL){
		perror("Error al cargar el log");
		exit(EXIT_FAILURE);
	}

}

int identificar_cpu(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s [identificador]\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Liberar memoria si ya estaba asignado
    if (cpu_id != NULL) {
        free(cpu_id);
    }

    // Asignar nuevo ID (duplicando el string para seguridad)
    cpu_id = strdup(argv[1]);
    if (cpu_id == NULL) {
        perror("Error al asignar memoria para cpu_id");
        return EXIT_FAILURE;
    }

    printf("CPU [%s] iniciada correctamente.\n", cpu_id);
    return EXIT_SUCCESS;
}

void inicializar_config(){

	t_config* cpu_config = config_create("cpu.config");
	
	if(cpu_config == NULL){
		perror("Error al cargar el config");
		exit(EXIT_FAILURE);
	}



IP_MEMORIA = config_get_string_value(cpu_config,"IP_MEMORIA");
PUERTO_MEMORIA = config_get_string_value(cpu_config,"PUERTO_MEMORIA");
IP_KERNEL = config_get_string_value(cpu_config,"IP_KERNEL");
PUERTO_KERNEL_DISPATCH = config_get_string_value(cpu_config,"PUERTO_KERNEL_DISPATCH");
PUERTO_KERNEL_INTERRUPT = config_get_string_value(cpu_config,"PUERTO_KERNEL_INTERRUPT");
//ENTRADAS_TLB = config_get_int_value(cpu_config,"ENTRADAS_TLB");
REEMPLAZO_TLB = config_get_string_value(cpu_config,"REEMPLAZO_TLB");
ENTRADAS_CACHE = config_get_int_value(cpu_config,"ENTRADAS_CACHE");
REEMPLAZO_CACHE = config_get_string_value(cpu_config,"REEMPLAZO_CACHE");
RETARDO_CACHE = config_get_int_value(cpu_config,"RETARDO_CACHE");
LOG_LEVEL = config_get_string_value(cpu_config,"LOG_LEVEL");
}




 int pedir_proxima_instruccion (int aux_pc, int aux_pid , bool *flag_syscall){

    
    //conectar a memoria
    int fd_memoria = crear_conexion(IP_MEMORIA,PUERTO_MEMORIA);


    struct MyStructureMessage msg_memoria ;

    // 2. Solo asignamos el nombre (usamos strdup para copiar el string)
    msg_memoria.name = strdup(cpu_id); // le pasamos el name del CPU a memoria
    msg_memoria.message = "Request proxima instruccion"; // mensaje informativo del paquete 
    msg_memoria.messageType = IS_INSTRUCCION;  // Tipo mensaje que se envia/recibe
    msg_memoria.data.pcb.pc = aux_pc;
    msg_memoria.data.pcb.pid = aux_pid;


    // request
    enviar_struct(&msg_memoria,fd_memoria);

    free(msg_memoria.name);
    free(msg_memoria.message);
 
    // response
    int cod_op = recibir_operacion(fd_memoria);//espera de response 

    if (cod_op == PAQUETE ) // validamos que el msj enviado es un paquete
    {

             struct MyStructureMessage* recibido = recibir_struct(fd_memoria);

             if (recibido->messageType == IS_INSTRUCCION ){

                log_info(cpu_log,"Mensaje de %s" , recibido->name);
                log_info(cpu_log, "Instruccion recibida instruccion_custom %i" ,  recibido->data.instruccion);

                return recibido->data.instruccion;
             }
             if(recibido->messageType == IS_SYSCALL){

                *flag_syscall = true;

                return recibido->data.syscall
             }




    }
    
    //libero conexion
    liberar_conexion(fd_memoria);

 }



bool interpretar_ejecutar_instruccion(int instruccion){

    log_info(cpu_log, "DECODIFICANDO INSTRUCCCION");
    switch (instruccion)
    {
    case NOOP:
        log_info(cpu_log, "EJECUTANDO NOOP");
        return true;
        break;
    
    case READ:
            log_info(cpu_log, "EJECUTANDO READ");
            return true;
        break;
    
    case WRITE:
        log_info(cpu_log, "EJECUTANDO WRITE");
        return true;
        break;
    
    
    default:
    log_info(cpu_log, "NO SE PUDO DECODIFICAR INSTRUCCION");
        return false;
        break;
    }

}


void loguear_syscall (int syscall){



    switch (syscall)
    {
        
        case INIT_PROC:
        /* code */
        log_info(cpu_log , "SYSCALL INIT_PROC");
        break;
       
        case EXIT:
        /* code */
        log_info(cpu_log , "SYSCALL EXIT");
        break;

        case DUMP_MEMORY:
        /* code */
        log_info(cpu_log , "SYSCALL DUMP_MEMORY");

        break;

         case IO:
        /* code */
        log_info(cpu_log , "SYSCALL IO");

        break;
    
    default:

         log_info(cpu_log , "SYSCALL FUERA DE CONTROL");
        break;
    }

}







void* atender_dispatch_kernel(void* fd_dispositivo_ptr) {

    int fd_dispositivo = *((int*)fd_dispositivo_ptr);  // Convertir el puntero a descriptor de archivo
    
    t_list* lista;

    //t_log* cpu_log = log_create("cpu.log", "cpu_log", 1, LOG_LEVEL_INFO);

    while(1) {
    int cod_op = recibir_operacion(fd_dispositivo);
    switch (cod_op) {
        case MENSAJE:
            recibir_mensaje(fd_dispositivo, cpu_log);
            break;
        case PAQUETE:

             struct MyStructureMessage* recibido = recibir_struct(fd_dispositivo);

							
                            if (recibido.messageType = CPU_INI_NAME )
                                {
                                            // Accede y manipula los campos del struct solo handshake primer conexion
                                        log_info(cpu_log, "Response recibido: %s", recibido->name);
                                        log_info(cpu_log, "Mensaje recibido: %s", recibido->message);
                        
                                        free(recibido->name);
                                        free(recibido->message);
                                        free(recibido);
                                }

                            
                                

                              if (recibido.messageType = DISPATCH ){


                                    // inicio de proceso de intrucciones

                                    // FETCH recibir PID y PC

                                    log_info(cpu_log, "DISPATCH  : program counter - %s", recibido->pc);
                                    log_info(cpu_log, "DISPATCH : process ID - %s", recibido->pid);

                                    int aux_pc = 0 ,  aux_pid = 0; 
                                    
                                    aux_pc = recibido->pc;
                                    aux_pid = recibido->pid;

                                    bool flag_syscall = false;

                                    // ciclo de instruccion
                                    while (check_interrupt() ){ // verificar interrupciones antes de ejecutar ciclo de instruccion
                                        
                                        // pedir intruccion a memoria
                                        int instruccion = pedir_proxima_instruccion (aux_pc, aux_pid, &flag_syscall ); 
                                        
                                        //decode y execute
                                        if (interpretar_ejecutar_instruccion(instruccion) && flag_syscall == false)
                                        {
                                            //incrementar PC
                                            aux_pc ++;
                                        }
                                        if (flag_syscall)
                                        {
                                            loguear_syscall(instruccion);

                                            break; //SALGO DE WHILE
                                        }

                                    }


                                    //RESPONDER A KERNEL CON DATOS ACTUALIZADOS DE PROCESO

                                        struct MyStructureMessage msg_response_kernel ;

                                        // 2. Solo asignamos el nombre (usamos strdup para copiar el string)
                                        msg_response_kernel.name = strdup(cpu_id); // le pasamos el name del CPU a KERNEl
                                        msg_response_kernel.message = "Response fin de ciclo de instruccion"; // mensaje informativo del paquete 
                                        msg_response_kernel.messageType = DISPATCH;  // Tipo mensaje que se envia/recibe
                                        msg_response_kernel.data.pcb.pc = aux_pc;
                                        msg_response_kernel.data.pcb.pid = aux_pid;


                                        // request
                                        enviar_struct(&msg_response_kernel,fd_cpu_kernel_dispatch);


                                        free(msg_response_kernel);

                                  


                              }

            break;
        case -1:
            //dificil que ocurra este caso
            log_error(cpu_log, "DISPATCH - El cliente se desconectó. Terminando hilo.");
            break;
        default:
            log_warning(cpu_log, "Operación desconocida.");
            break;
    }
}

    return NULL;
}






void* atender_interrupt_kernel(void* fd_dispositivo_ptr) {

    int fd_dispositivo = *((int*)fd_dispositivo_ptr);  // Convertir el puntero a descriptor de archivo
    
    t_list* lista;
    //t_log* cpu_log = log_create("cpu.log", "cpu_log", 1, LOG_LEVEL_INFO);

    while(1) {
    int cod_op = recibir_operacion(fd_dispositivo);
    switch (cod_op) {
        case MENSAJE:
            recibir_mensaje(fd_dispositivo, cpu_log);
            break;
        case PAQUETE:

             struct MyStructureMessage* recibido = recibir_struct(fd_dispositivo);

							if (recibido != NULL ) {




                            if (recibido.messageType = CPU_INI_NAME )
                                {
                                            // Accede y manipula los campos del struct solo handshake primer conexion
                                        log_info(cpu_log, "Response recibido: %s", recibido->name);
                                        log_info(cpu_log, "Mensaje recibido: %s", recibido->message);
                        
                                        free(recibido->name);
                                        free(recibido->message);
                                        free(recibido);
                                }

                              if (recibido.messageType = IS_INTERRUPCION ){


                                   // gestionar interrupciones



                              }
								

                            }

            break;
        case -1:
            //dificil que ocurra este caso
            log_error(cpu_log, "INTERRUPT - El cliente se desconectó. Terminando hilo.");
            break;
        default:
            log_warning(cpu_log, "Operación desconocida.");
            break;
    }
}

    return NULL;
}