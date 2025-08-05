#ifndef CPU_H
#define CPU_H

#include <utils/conexiones.h>
#include <commons/config.h>
#include <stdio.h>
#include <signal.h>
#include <stdatomic.h>



extern char* IP_MEMORIA;
extern char* PUERTO_MEMORIA;
extern char* IP_KERNEL;
extern char* PUERTO_KERNEL_DISPATCH;
extern char* PUERTO_KERNEL_INTERRUPT;
extern int   ENTRADAS_TLB;
extern char* REEMPLAZO_TLB;
extern int   ENTRADAS_CACHE;
extern char* REEMPLAZO_CACHE;
extern int   RETARDO_CACHE;
extern char* LOG_LEVEL;



extern t_config* cpu_config;
extern t_log* cpu_log;
extern char* cpu_id ;

extern int fd_cpu_kernel_interrupt;
extern int fd_cpu_kernel_dispatch;

int inicializar_cpu();
int identificar_cpu(int argc, char *argv[]); 
void inicializar_log();
void inicializar_config();
void* atender_dispatch_kernel(void* fd_dispositivo_ptr);
void* atender_interrupt_kernel(void* fd_dispositivo_ptr);

    // void verificar_cache_paginas();
    // void verificar_TLB();
    // void verificar_memoria();


    // pedir intruccion a memoria
    int pedir_proxima_instruccion (int aux_pc, int aux_pid); 
                                        
    //decode y execute
    bool interpretar_ejecutar_instruccion( int instruccion);

    void loguear_syscall (int syscall);
    
    // void check_interrupt();

    // INSTRUCCIONES
    void intruccion_noop ();

    void instruccion_write (int direccion , char datos);

    void intruccion_read (int direccion , int size);

    void instruccion_goto(int valor);

    //syscalls

    void syscall_io(int dispositivo, int tiempo);

    void syscall_init_proc(char path_instrucciones, int size);

    void syscall_dump_mem();

    void syscall_exit ();

#endif