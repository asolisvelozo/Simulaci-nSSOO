#include <utils/conexiones.h>

bool cpuLibre=true;
char* estadoPid;
int nextPID=0;
int nextPC=0;


char* convIntString(int numero) {
    // Asignar suficiente espacio para el número, considerando el signo y el terminador nulo
    char *str = (char*) malloc(12 * sizeof(char)); // Tamaño suficiente para un int
    sprintf(str, "%d", numero); // Formatear el número
    return str;
}

int crear_conexion(char *ip, char* puerto)
{
	struct addrinfo hints;
	struct addrinfo *server_info;

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;

	getaddrinfo(ip, puerto, &hints, &server_info);

	// Ahora vamos a crear el socket.
	int socket_cliente = socket(server_info->ai_family,
                         server_info->ai_socktype,
                         server_info->ai_protocol);
	// Ahora que tenemos el socket, vamos a conectarlo
	while (true)
	{
		if(connect( socket_cliente, server_info->ai_addr, server_info->ai_addrlen) == 0){
        freeaddrinfo(server_info);
		return socket_cliente;	

		} 
	}

	
	
}

int iniciar_servidor(char* puerto, t_log* un_log, char* msj_servidor){

	int socket_servidor;

	struct addrinfo hints, *servinfo;

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_UNSPEC; 
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;

	getaddrinfo(NULL, puerto, &hints, &servinfo);

	socket_servidor = socket(servinfo->ai_family,
                        servinfo->ai_socktype,
                        servinfo->ai_protocol);

	// Asociamos el socket a un puerto
      bind(socket_servidor, servinfo->ai_addr, servinfo->ai_addrlen);
	// Escuchamos las conexiones entrantes
      listen(socket_servidor, SOMAXCONN);

	freeaddrinfo(servinfo);
	log_info(un_log, "SERVER: %s", msj_servidor);//pasamos el mensaje por parametro

	return socket_servidor;

}

int esperar_cliente(int socket_servidor, t_log* un_log, char* msj) //Agregar log para pasarlo por parametro 
{
	// Aceptamos un nuevo cliente
	int socket_cliente = accept(socket_servidor, NULL, NULL);
	log_info(un_log, "Se conecto un cliente: %s!", msj);

	return socket_cliente;
}

int recibir_operacion(int socket_cliente)
{
	int cod_op;
	if(recv(socket_cliente, &cod_op, sizeof(int), MSG_WAITALL) > 0)
		return cod_op;
	else
	{
		//close(socket_cliente);
		return -1;
	}
}

void terminar_program(t_log* logger){
       log_destroy(logger);
 }
//---------------------------------------------------------------------------------------------
void* recibir_mensaje(int socket_cliente, t_log* logger)
{
	int size;
    char* buffer = recibir_buffer(&size, socket_cliente);
    // NO cerrar el socket aquí
    log_info(logger, "Me llego el mensaje: %s", buffer);
    return buffer;

}


// struct MyStructureMessage* recibir_struct(int socket_cliente) {
//     t_list* valores = recibir_paquete(socket_cliente);

//     struct MyStructureMessage* my_struct = malloc(sizeof(struct MyStructureMessage));

//     // Extrae `name` de la lista
//     int* name_len = list_remove(valores, 0);
//     my_struct->name = malloc(*name_len);
//     memcpy(my_struct->name, list_remove(valores, 0), *name_len);

//     // Extrae `message` de la lista
//     int* message_len = list_remove(valores, 0);
//     my_struct->message = malloc(*message_len);
//     memcpy(my_struct->message, list_remove(valores, 0), *message_len);

//     // Libera los elementos restantes de la lista
//     list_destroy_and_destroy_elements(valores, free);

//     return my_struct;
// }

struct MyStructureMessage* recibir_struct(int socket_cliente) {
    
    t_list* valores = recibir_paquete(socket_cliente);

    struct MyStructureMessage* my_struct = malloc(sizeof(struct MyStructureMessage));

    //Extrae `name` de la lista
    int* name_len = list_remove(valores, 0);
    my_struct->name = malloc(*name_len);
    memcpy(my_struct->name, list_remove(valores, 0), *name_len);

    int* message_len = list_remove(valores, 0);
    my_struct->message = malloc(*message_len);
    memcpy(my_struct->message, list_remove(valores, 0), *message_len);

    // Extrae `messageType` de la lista
    int* message_type_ptr = list_remove(valores, 0);
    my_struct->messageType = *message_type_ptr;
    free(message_type_ptr);

    // Extrae datos específicos según `messageType`
    switch (my_struct->messageType) {
        case 0: // DEAFULT
        printf("DEFAULT");
        break;


        case 1: // ContextoEjecucion
            my_struct->data.contextoEjecucion.pid = *(int*)list_remove(valores, 0);
            my_struct->data.contextoEjecucion.base = *(int*)list_remove(valores, 0);
            my_struct->data.contextoEjecucion.limite = *(int*)list_remove(valores, 0);
            break;

        case 2: // RegistrosCPU
            memcpy(&(my_struct->data.registrosCPU.ax), list_remove(valores, 0), sizeof(int) * 9);
            break;

        case 3: // PCB
            my_struct->data.pcb.pid = *(int*)list_remove(valores, 0);
            my_struct->data.pcb.pc = *(int*)list_remove(valores, 0);
            // Recibir metricas_estado
            int* cantidad_metricas_estado = list_remove(valores, 0);
            my_struct->data.pcb.metricas_estado = list_create();

            for (int i = 0; i < *cantidad_metricas_estado; i++) {
                int* metrica = list_remove(valores, 0);
                list_add(my_struct->data.pcb.metricas_estado, metrica);
            }
            free(cantidad_metricas_estado);

            // Recibir metricas_estado_tiempo
            int* cantidad_metricas_estado_tiempo = list_remove(valores, 0);
            my_struct->data.pcb.metricas_estado_tiempo = list_create();

            for (int i = 0; i < *cantidad_metricas_estado_tiempo; i++) {
                int* tiempo = list_remove(valores, 0);
                list_add(my_struct->data.pcb.metricas_estado_tiempo, tiempo);
            }
            free(cantidad_metricas_estado_tiempo);
                    break;

             case 4: // TCB
                    my_struct->data.tcb.TID = *(int*)list_remove(valores, 0);
                    my_struct->data.tcb.prioridad = *(int*)list_remove(valores, 0);
                    break;
            
            case CPU_INI_NAME: // DEAFULT
                    printf("DEFAULT");
                    break;
                }

            
            // Libera los elementos restantes de la lista
            list_destroy_and_destroy_elements(valores, free);

    return my_struct;
};
// instanciar de la siguiente manera ->  enviar_struct(&struct_con_datos , conexion);

// void enviar_struct(struct MyStructureMessage* my_struct, int socket_cliente) {
//     t_paquete* paquete = crear_paquete();

//     // Agrega `name` al paquete
//     int name_len = strlen(my_struct->name) + 1;
//     agregar_a_paquete(paquete, &name_len, sizeof(int));         // Enviar longitud
//     agregar_a_paquete(paquete, my_struct->name, name_len);      // Enviar `name`

//     // Agrega `message` al paquete
//     int message_len = strlen(my_struct->message) + 1;
//     agregar_a_paquete(paquete, &message_len, sizeof(int));      // Enviar longitud
//     agregar_a_paquete(paquete, my_struct->message, message_len); // Enviar `message`

//     // Envía el paquete completo
//     enviar_paquete(paquete, socket_cliente);

//     // Libera la memoria del paquete
//     eliminar_paquete(paquete);
// }
void enviar_struct(struct MyStructureMessage* my_struct, int socket_cliente) {
    t_paquete* paquete = crear_paquete();

    // Agrega `name` al paquete
    int name_len = strlen(my_struct->name) + 1;
    agregar_a_paquete(paquete, &name_len, sizeof(int));         // Enviar longitud de `name`
    agregar_a_paquete(paquete, my_struct->name, name_len);      // Enviar `name`

    // Agrega `message` al paquete
    int message_len = strlen(my_struct->message) + 1;
    agregar_a_paquete(paquete, &message_len, sizeof(int));         // Enviar longitud de `message`
    agregar_a_paquete(paquete, my_struct->message, message_len);      // Enviar `message`

    // Agrega `messageType` al paquete
    agregar_a_paquete(paquete, &(my_struct->messageType), sizeof(int));

    // Agrega datos según `messageType`
    switch (my_struct->messageType) {

        case 0: // DEAFULT
            printf("DEFAULT");
            break;

        case 1: // ContextoEjecucion
            agregar_a_paquete(paquete, &(my_struct->data.contextoEjecucion.pid), sizeof(int));
            agregar_a_paquete(paquete, &(my_struct->data.contextoEjecucion.base), sizeof(int));
            agregar_a_paquete(paquete, &(my_struct->data.contextoEjecucion.limite), sizeof(int));
            break;

        case 2: // RegistrosCPU
            agregar_a_paquete(paquete, &(my_struct->data.registrosCPU.ax), sizeof(int) * 9);
            break;

        case 3: // PCB
            agregar_a_paquete(paquete, &(my_struct->data.pcb.pid), sizeof(int));
            agregar_a_paquete(paquete, &(my_struct->data.pcb.pc), sizeof(int));

            // Serializar metricas_estado
            int cantidad_metricas_estado = list_size(my_struct->data.pcb.metricas_estado);
            agregar_a_paquete(paquete, &cantidad_metricas_estado, sizeof(int)); // Mandar cantidad de métricas

            for(int i = 0; i < cantidad_metricas_estado; i++) {
                int* metrica = list_get(my_struct->data.pcb.metricas_estado, i);
                agregar_a_paquete(paquete, metrica, sizeof(int)); // Mandar cada métrica (asumiendo que es int)
            }

            // Serializar metricas_estado_tiempo
            int cantidad_metricas_estado_tiempo = list_size(my_struct->data.pcb.metricas_estado_tiempo);
            agregar_a_paquete(paquete, &cantidad_metricas_estado_tiempo, sizeof(int)); // Mandar cantidad de tiempos

            for(int i = 0; i < cantidad_metricas_estado_tiempo; i++) {
                int* tiempo = list_get(my_struct->data.pcb.metricas_estado_tiempo, i);
                agregar_a_paquete(paquete, tiempo, sizeof(int)); // Mandar cada tiempo (asumiendo que es int)
            }
            break;

        case 4: // TCB
            agregar_a_paquete(paquete, &(my_struct->data.tcb.TID), sizeof(int));
            agregar_a_paquete(paquete, &(my_struct->data.tcb.prioridad), sizeof(int));
            break;

        case 5: // CPU_INI_NAME
        printf("Agregar log envio de identificador de CPU");
        break;
    }

    // Envía el paquete completo
    enviar_paquete(paquete, socket_cliente);

    // Libera la memoria del paquete
    eliminar_paquete(paquete);
}








void enviar_mensaje(char* mensaje, int socket_cliente)
{
	t_paquete* paquete = malloc(sizeof(t_paquete));

	paquete->codigo_operacion = MENSAJE;
	paquete->buffer = malloc(sizeof(t_buffer));
	paquete->buffer->size = strlen(mensaje) + 1;
	paquete->buffer->stream = malloc(paquete->buffer->size);
	memcpy(paquete->buffer->stream, mensaje, paquete->buffer->size);

	int bytes = paquete->buffer->size + 2*sizeof(int);

	void* a_enviar = serializar_paquete(paquete, bytes);

	//send(socket_cliente, a_enviar, bytes, 0);

	if (send(socket_cliente, a_enviar, bytes, 0) == -1) {
    perror("Error al enviar mensaje");
	}
	free(a_enviar);
	eliminar_paquete(paquete);
}


t_paquete* crear_paquete(void)
{
	t_paquete* paquete = malloc(sizeof(t_paquete));
	paquete->codigo_operacion = PAQUETE;
	crear_buffer(paquete);
	return paquete;
}



void agregar_a_paquete(t_paquete* paquete, void* valor, int tamanio)
{
	paquete->buffer->stream = realloc(paquete->buffer->stream, paquete->buffer->size + tamanio + sizeof(int));

	memcpy(paquete->buffer->stream + paquete->buffer->size, &tamanio, sizeof(int));
	memcpy(paquete->buffer->stream + paquete->buffer->size + sizeof(int), valor, tamanio);
	paquete->buffer->size += tamanio + sizeof(int);
}



void enviar_paquete(t_paquete* paquete, int socket_cliente)
{
	int bytes = paquete->buffer->size + 2*sizeof(int);
	void* a_enviar = serializar_paquete(paquete, bytes);

	send(socket_cliente, a_enviar, bytes, 0);

	free(a_enviar);
}

void* serializar_paquete(t_paquete* paquete, int bytes)
{
	void * magic = malloc(bytes);
	int desplazamiento = 0;

	memcpy(magic + desplazamiento, &(paquete->codigo_operacion), sizeof(int));
	desplazamiento+= sizeof(int);
	memcpy(magic + desplazamiento, &(paquete->buffer->size), sizeof(int));
	desplazamiento+= sizeof(int);
	memcpy(magic + desplazamiento, paquete->buffer->stream, paquete->buffer->size);
	desplazamiento+= paquete->buffer->size;

	return magic;
}

void eliminar_paquete(t_paquete* paquete)
{
	free(paquete->buffer->stream);
	free(paquete->buffer);
	free(paquete);
}

void crear_buffer(t_paquete* paquete)
{
	paquete->buffer = malloc(sizeof(t_buffer));
	paquete->buffer->size = 0;
	paquete->buffer->stream = NULL;
}

void liberar_conexion(int socket_cliente)
{
	close(socket_cliente);
}

void* recibir_buffer(int* size, int socket_cliente)
{
	void * buffer;
	t_log* buffer_log = log_create("buffer.log", "BUFFER_LOG_CONEXIONES", 1, LOG_LEVEL_ERROR);
	// recv(socket_cliente, size, sizeof(int), MSG_WAITALL);
	// buffer = malloc(*size);
	// recv(socket_cliente, buffer, *size, MSG_WAITALL);

   // Recibe el tamaño primero
    if (recv(socket_cliente, size, sizeof(int), MSG_WAITALL) <= 0) {
        log_error(buffer_log, "Error al recibir tamaño del paquete.");
        return NULL; // Error, no se recibió el tamaño
    }

    // Valida el tamaño recibido
    if (*size <= 0) {
        log_error(buffer_log, "Tamaño de paquete inválido.");
        return NULL;
    }

    // Asigna memoria para el buffer completo
    buffer = malloc(*size);
    if (recv(socket_cliente, buffer, *size, MSG_WAITALL) <= 0) {
        log_error(buffer_log, "Error al recibir datos del paquete.");
        free(buffer);
        return NULL;
    }

	return buffer;
}



// void recibir_buffer_2(int* size, int socket_cliente)
// {
// 	void * buffer;

// 	recv(socket_cliente, size, sizeof(int), MSG_WAITALL);
// 	buffer = malloc(*size);
// 	recv(socket_cliente, buffer, *size, MSG_WAITALL);

// 	return buffer;
// }


t_list* recibir_paquete(int socket_cliente)
{
	t_log* recibir_paquete_log = log_create("recibir_paquetes.log", "BUFFER_LOG_PAQUETES", 1, LOG_LEVEL_ERROR);
	int size;
	int desplazamiento = 0;
	void * buffer;
	t_list* valores = list_create();
	int tamanio;

	buffer = recibir_buffer(&size, socket_cliente);

	if (buffer == NULL) {
        // Error en recibir el buffer, retornar una lista vacía o manejar el error
        return valores;
    }


    // Verifica que el tamaño sea mayor que cero
    if (size <= 0) {
        free(buffer);
        return valores; // O maneja el error según corresponda
    }

	// while(desplazamiento < size)
	// {
	// 	memcpy(&tamanio, buffer + desplazamiento, sizeof(int));
	// 	desplazamiento+=sizeof(int);
	// 	char* valor = malloc(tamanio);
	// 	memcpy(valor, buffer+desplazamiento, tamanio);
	// 	desplazamiento+=tamanio;
	// 	list_add(valores, valor);
	// }

	  while (desplazamiento < size) {
        // Verifica que podemos leer `tamanio` desde el buffer
        if (desplazamiento + sizeof(int) > size) {
            log_error(recibir_paquete_log, "Error: tamaño de desplazamiento fuera de límites");
            break;
        }

        memcpy(&tamanio, buffer + desplazamiento, sizeof(int));
        desplazamiento += sizeof(int);

        // Verifica que `tamanio` es válido antes de hacer `malloc`
        if (tamanio <= 0 || desplazamiento + tamanio > size) {
            log_error(recibir_paquete_log, "Error: tamaño de dato inválido o fuera de límites");
            break;
        }

        char* valor = malloc(tamanio);
        memcpy(valor, buffer + desplazamiento, tamanio);
        desplazamiento += tamanio;

        list_add(valores, valor);
    }
	free(buffer);
	return valores;
}


bool estaVacia(void* raiz){
     bool condicion=false;
	 if(raiz==NULL){
        condicion=true;
	 }
	 return condicion;
}

void crearPCB(struct PCB* pcb1){
    
    pcb1->pid=nextPID++;
    pcb1->pc=nextPC++;
    pcb1->metricas_estado= list_create();
    pcb1->metricas_estado_tiempo=list_create();

}



