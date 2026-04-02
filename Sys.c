#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif

void Sys_halt(){
    printf("\n [Sys] System halted.\n");
    exit(0);
}

extern void Memory_init(void);

extern void Math_init(void);
extern void String_init(void);
extern void Main_main(void);

void Sys_wait(int duration){
    #ifdef _WIN32
        Sleep(duration ); 
    #else
        usleep(duration * 1000); // usleep takes microseconds
    #endif
}

void Sys_error(int errorCode){
    printf("\n [Sys] Error: %d Fatal System Error\n", errorCode);
    Sys_halt(); 
}

void Sys_init(){
    printf("[SYS] boosting virtual machine...\n");
    Memory_init();
    Math_init();
    String_init();

    printf("[SYS] Handing control to Main.main()...\n");
    Main_main();

    Sys_halt();

}


int main(){
    Sys_init();
    return 0;   
}


