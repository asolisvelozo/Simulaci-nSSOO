#include <memoria.h>

char* PUERTO_ESCUCHA = NULL;
int TAM_MEMORIA= 0;
int TAM_PAGINA= 0;
int ENTRADAS_POR_TABLA=0;
int CANTIDAD_NIVELES=0;
int RETARDO_MEMORIA=0;
char* PATH_SWAPFILE=NULL;
int RETARDO_SWAP=0;
char* LOG_LEVEL=NULL;
char* DUMP_PATH=NULL;

t_log* memory_log = NULL;
char* mensaje=NULL;

int socket_kernel;

char* leido=NULL;

//Codigo provisorio, memoria no se comporta asi, es para probar kernel

void levantarServidor() {
    inicializar_config();
    inicializar_log();


    log_info(memory_log, "Este es el puerto: %s", PUERTO_ESCUCHA);

    int servidor_fd = iniciar_servidor(PUERTO_ESCUCHA, memory_log, "Servidor de Memoria iniciado");

    while (1) {
        int cliente_fd = esperar_cliente(servidor_fd, memory_log, "Nuevo cliente conectado");

        // Mantener al cliente conectado para múltiples operaciones
        while (1) {
            int cod_op = recibir_operacion(cliente_fd);

            if (cod_op == -1) {
                log_error(memory_log, "Cliente desconectado");
                break;
            }

            switch (cod_op) {
                case MENSAJE:
                    mensaje = recibir_mensaje(cliente_fd, memory_log);
                    leido= readline(">>");
                    if(strcmp(leido, "si")==0){
                        enviar_mensaje("si", cliente_fd);
                        free(leido);
                    }
                    break;

                case PAQUETE:
                    log_info(memory_log, "Recibido un paquete");
                    break;

                default:
                    log_warning(memory_log, "Operación desconocida");
                    break;
            }
        }
        


        close(cliente_fd); // ahora solo se cierra cuando el cliente realmente se desconecta
    }
}
    


void inicializar_log(){

	memory_log = log_create( "memory.log", "LOGGER_MEMORY", 1, LOG_LEVEL_INFO);
	if(memory_log == NULL){
		perror("Error al cargar el log");
		exit(EXIT_FAILURE);
	}
}



void inicializar_config(){

	t_config* memory_config = config_create("memoria.config");
	
	if(memory_config == NULL){
		perror("Error al cargar el config");
		exit(EXIT_FAILURE);
	}
    
	PUERTO_ESCUCHA = config_get_string_value(memory_config,"PUERTO_ESCUCHA");
    TAM_MEMORIA = config_get_int_value(memory_config,"TAM_MEMORIA");
    TAM_PAGINA= config_get_int_value(memory_config, "TAM_PAGINA");
    ENTRADAS_POR_TABLA= config_get_int_value(memory_config, "ENTRADAS_POR_TABLA");
    CANTIDAD_NIVELES=config_get_int_value(memory_config, "CANTIDAD_NIVELES");
    RETARDO_MEMORIA= config_get_int_value(memory_config, "RETARDO_MEMORIA");
    PATH_SWAPFILE=config_get_string_value(memory_config, "PATH_SWAPFILE");
    RETARDO_SWAP=config_get_int_value(memory_config, "RETARDO_SWAP");
    LOG_LEVEL=config_get_string_value(memory_config, "LOG_LEVEL");
    DUMP_PATH=config_get_string_value(memory_config, "DUMP_PATH");

}

void finalizar_log() {
    log_destroy(memory_log);
}


