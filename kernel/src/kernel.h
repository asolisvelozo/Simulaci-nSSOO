#ifndef KERNEL_H
#define KERNEL_H

#include <utils/conexiones.h>
#include <commons/config.h>
#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <commons/collections/queue.h>


extern char* IP_MEMORIA ;
extern char* PUERTO_MEMORIA ;
extern char* PUERTO_ESCUCHA_DISPATCH ;
extern char* PUERTO_ESCUCHA_INTERRUPT ;
extern char* PUERTO_ESCUCHA_IO;
extern char* ALGORITMO_PLANIFICACION ;
extern int   TIEMPO_SUSPENSION ;    
extern char* LOG_LEVEL;

extern t_config* kernel_config;
extern t_log* kernel_log;




extern int fd_kernel_interrupt;
extern int fd_kernel_dispatch;

typedef struct {
    int fd_dispatch;
    int fd_interrupt;
} client_connection_t;




int inicializar_kernel();
void inicializar_log();
void inicializar_config();
void* atender_dispositivos(void* fd_dispositivo_ptr);
void planificador_largo_plazo(PCB* pcb1);
void planificador_corto_plazo(PCB* pcb1);
void SJF_con_Desalojo();
void SJF_sin_Desalojo();
void fifo(PCB* pcb1);
void* handle_client_connection(void* arg);
void* accept_clients_on_socket(void* socket_fd_ptr);


#endif 