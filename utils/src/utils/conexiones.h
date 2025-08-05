#ifndef UTILS_CONEXIONES_H_
#define UTILS_CONEXIONES_H_

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <string.h>
#include <commons/log.h>
#include <commons/config.h>
#include <commons/collections/list.h>
#include <assert.h>
#include <readline/readline.h>
#include <commons/string.h>
#include <pthread.h>



#define MEMORIA_CONFIG_PATH ""
#define KERNEL_CONFIG_PATH "/home/mendiox/Documentos/proyectos/utn/tp-2025-1c-kernel-squad/kernel/kernel.config"
#define CPU_CONFIG_PATH "/home/mendiox/Documentos/proyectos/utn/tp-2025-1c-kernel-squad/cpu/cpu.log"
#define IO_CONFIG_PATH ""


extern bool cpuLibre;

typedef struct{
    
}t_mensaje;

typedef enum
{
	MENSAJE,
	PAQUETE,
	HANDSHAKE,
	RPTA_HANDSHAKE
}op_code;


typedef enum
{   NONE_SYSCALL,
    INIT_PROC,
    EXIT,
    DUMP_MEMORY,
    IO,

}syscall_custom;


typedef enum
{   NONE_INSTRUCCION,
    NOOP,
    READ,
    WRITE,
    

}instruccion_custom;

typedef enum
{   
    DEFAULT,
	CONTEXTO_EJECUCION,
	REGISTROS_CPU,
	PCB_MESSAGE,
	TCB_MESSAGE,
    CPU_INI_NAME,
    IS_INTERRUPCION,
    IS_SYSCALL,
    DISPATCH,
    IS_INSTRUCCION
}message_code;

typedef struct
{
	int size;
	void* stream;
} t_buffer;

typedef struct
{
	op_code codigo_operacion;
	t_buffer* buffer;
} t_paquete;


// Estructuras para la memoria de sistema
typedef struct {
    int pid; // PID del proceso
    int base; // Dirección base del proceso en la memoria de usuario
    int limite; // Límite del proceso en la memoria de usuario
} ContextoEjecucion;

typedef struct {
    int ax, bx, cx, dx, ex, fx, gx, hx; // Registros de CPU para cada hilo
    int pc; // Contador de programa (Program Counter)
} RegistrosCPU;


typedef struct PCB
{
    int pid; //Identificador del proceso(Tienen que ser distintos entre sí)
    int pc; //Número entero que empiece en 0
    t_list* metricas_estado;  //un listado de estados contabilizando la cantidad de veces que el proceso estuvo en cada uno de ellos.
    t_list* metricas_estado_tiempo; //Métricas de tiempo por estado, un listado con los tiempos en los que permaneció el proceso en cada estado.

}PCB;


typedef struct{
    int TID; //ESTE
    int prioridad; //ESTE
     
}TCB;

struct MyStructureMessage {
    char* name; //cpu-memoria-kernel-io
    char* message;
    message_code messageType;
      union {
        ContextoEjecucion contextoEjecucion;
        RegistrosCPU registrosCPU;
        PCB pcb;
        TCB tcb;
        instruccion_custom instruccion;
        syscall_custom syscall;
    } data;

};






//Operaciones Servidor
int iniciar_servidor(char* puerto, t_log* un_log, char* msj_servidor);
int esperar_cliente(int socket_servidor, t_log* un_log, char* msj);

//Operaciones Cliente
int crear_conexion(char *ip, char* puerto);

//Operaciones de Servidor y Cliente
void terminar_program(t_log* logger);
int recibir_operacion(int socket_cliente);
void* recibir_mensaje(int socket_cliente, t_log* logger);
void enviar_mensaje(char* mensaje, int socket_cliente);
t_paquete* crear_paquete(void);
void agregar_a_paquete(t_paquete* paquete, void* valor, int tamanio);
void enviar_paquete(t_paquete* paquete, int socket_cliente);
void liberar_conexion(int socket_cliente);
void eliminar_paquete(t_paquete* paquete);
//void paquete(int);
void* serializar_paquete(t_paquete* paquete, int bytes);
void crear_buffer(t_paquete* paquete);
void* recibir_buffer(int* size, int socket_cliente);
t_list* recibir_paquete(int socket_cliente);
bool estaVacia(void* raiz);


void enviar_struct(struct MyStructureMessage* my_struct, int socket_cliente);


struct MyStructureMessage* recibir_struct(int socket_cliente);
void recibir_buffer_2(int* size, int socket_cliente);

#endif