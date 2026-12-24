#define _POSIX_C_SOURCE 200809L
#include <math.h>
#include <time.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/times.h> /* для times() */


void print_time(const char * str) {
    struct timespec ts;
    struct tm lt;

    clock_gettime(CLOCK_REALTIME, &ts);
    localtime_r(&ts.tv_sec, &lt); 
    printf("[%02d:%02d:%02d.%03ld] %s",
       lt.tm_hour, lt.tm_min, lt.tm_sec, ts.tv_nsec / 1000000, str);
}

int main() {
    struct timespec ts, ts2;
    long long ns, ns2;

    printf("\nПример замера \"настенного\" времени (MONOTONIC CLOCK)\n\n");



    print_time("Sleeping for 0s...\n");
    clock_gettime(CLOCK_MONOTONIC, &ts);
    ns = ts.tv_sec * 1000000000LL + ts.tv_nsec;
    //printf("Monotonic time: %lld ns\n", ns);
    clock_gettime(CLOCK_MONOTONIC, &ts2);
    ns2 = ts2.tv_sec * 1000000000LL + ts2.tv_nsec;
    print_time("Stoped.\n");
    printf("Time diff: %lld ns\n\n", ns2 - ns);



    
    print_time("Sleeping for 1s...\n");
    clock_gettime(CLOCK_MONOTONIC, &ts);
    ns = ts.tv_sec * 1000000000LL + ts.tv_nsec;    
    sleep(1);
    clock_gettime(CLOCK_MONOTONIC, &ts2);
    ns2 = ts2.tv_sec * 1000000000LL + ts2.tv_nsec;
    print_time("Stoped.\n");
    printf("Time diff: %lld ns\n\n", ns2 - ns);



    print_time("Sleeping for 3s...\n");
    clock_gettime(CLOCK_MONOTONIC, &ts);
    ns = ts.tv_sec * 1000000000LL + ts.tv_nsec;
    sleep(3);    
    clock_gettime(CLOCK_MONOTONIC, &ts2);
    ns2 = ts2.tv_sec * 1000000000LL + ts2.tv_nsec;
    print_time("Stoped.\n");
    printf("Time diff: %lld ns\n\n", ns2 - ns);


    
    // print_time("Sleeping for 20s...\n");
    // clock_gettime(CLOCK_MONOTONIC, &ts);
    // ns = ts.tv_sec * 1000000000LL + ts.tv_nsec;    
    // sleep(20);
    // clock_gettime(CLOCK_MONOTONIC, &ts2);
    // ns2 = ts2.tv_sec * 1000000000LL + ts2.tv_nsec;
    // print_time("Stoped.\n");
    // printf("Time diff: %lld ns\n\n", ns2 - ns); // TODO may be overload...










    long ticks_per_sec = sysconf(_SC_CLK_TCK);
    printf("\nПример замера процессорного времени CPU (_SC_CLK_TCK =  %ld )\n\n", ticks_per_sec);


    struct tms t0, t1;
    double user,sys,wall;
    clock_t w0, w1;
    int i=0,x=0,z=0;




    printf("easy operation:\n");
    w0 = times(&t0); /* Возвращает количество тактов общего времени выполнения процесса (Стивенс 8.17) */
    {
        /* код, который измеряем ----> */
        x=0;
        x++;
        /* <------ */
    }
    w1 = times(&t1);
    user = (double)(t1.tms_utime - t0.tms_utime) / ticks_per_sec;
    sys  = (double)(t1.tms_stime - t0.tms_stime) / ticks_per_sec;
    wall = (double)(w1 - w0) / ticks_per_sec;
    printf("user %.3f s, sys %.3f s; wall %.3f s\n\n", user, sys, wall);






    printf("5s sleep operation:\n");
    w0 = times(&t0); /* Возвращает количество тактов общего времени выполнения процесса (Стивенс 8.17) */
    {
        sleep(6);
    }
    w1 = times(&t1);
    user = (double)(t1.tms_utime - t0.tms_utime) / ticks_per_sec;
    sys  = (double)(t1.tms_stime - t0.tms_stime) / ticks_per_sec;
    wall = (double)(w1 - w0) / ticks_per_sec;
    printf("user %.3f s, sys %.3f s; wall %.3f s\n\n", user, sys, wall);





    printf("1 heavy cycle:\n");
    w0 = times(&t0); /* Возвращает количество тактов общего времени выполнения процесса (Стивенс 8.17) */
    {
        /* код, который измеряем ----> */
        x=0;
        for(i=0;i<__INT_MAX__;i++) x++;
        /* <------ */
    }
    w1 = times(&t1);
    user = (double)(t1.tms_utime - t0.tms_utime) / ticks_per_sec;
    sys  = (double)(t1.tms_stime - t0.tms_stime) / ticks_per_sec;
    wall = (double)(w1 - w0) / ticks_per_sec;
    printf("user %.3f s, sys %.3f s; wall %.3f s\n\n", user, sys, wall);





    printf("10 heavy cycles:\n");
    w0 = times(&t0);
    /* код, который измеряем ----> */
    {   
        for(z=0; z<10; z++) {
            x=0;
            for(i=0;i<__INT_MAX__;i++) x++;
        }
        /* <------ */
    }
    w1 = times(&t1);
    user = (double)(t1.tms_utime - t0.tms_utime) / ticks_per_sec;
    sys  = (double)(t1.tms_stime - t0.tms_stime) / ticks_per_sec;
    wall = (double)(w1 - w0) / ticks_per_sec;
    printf("user %.3f s, sys %.3f s; wall %.3f s\n\n", user, sys, wall);


    return 0;
}


