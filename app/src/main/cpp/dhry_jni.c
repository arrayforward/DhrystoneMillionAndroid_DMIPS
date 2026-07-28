#define _GNU_SOURCE

#include <jni.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sched.h>

#include "dhry.h"

typedef struct {
    int core_id;
    double dmips_result;
    long duration_seconds;
} thread_data_t;

static pthread_mutex_t g_init_mutex = PTHREAD_MUTEX_INITIALIZER;
static volatile int g_initialized = 0;

static void *benchmark_thread(void *arg)
{
    thread_data_t *data = (thread_data_t *)arg;

    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(data->core_id, &cpuset);
    sched_setaffinity(0, sizeof(cpu_set_t), &cpuset);

    data->dmips_result = dhrystone_measure_dmips(data->duration_seconds);

    return NULL;
}

static void ensure_initialized(void)
{
    pthread_mutex_lock(&g_init_mutex);
    if (!g_initialized) {
        dhrystone_global_init();
        g_initialized = 1;
    }
    pthread_mutex_unlock(&g_init_mutex);
}

JNIEXPORT jdouble JNICALL
Java_com_example_dmips_DhrystoneJNI_runSingleCoreDhrystone(JNIEnv *env, jclass clazz,
                                                           jlong durationSeconds)
{
    ensure_initialized();
    return dhrystone_measure_dmips((long)durationSeconds);
}

JNIEXPORT jdouble JNICALL
Java_com_example_dmips_DhrystoneJNI_runMultiCoreDhrystone(JNIEnv *env, jclass clazz,
                                                          jlong durationSeconds)
{
    ensure_initialized();

    long num_cores = sysconf(_SC_NPROCESSORS_CONF);
    if (num_cores <= 0) num_cores = 4;

    pthread_t *threads = (pthread_t *)malloc(num_cores * sizeof(pthread_t));
    thread_data_t *thread_data = (thread_data_t *)malloc(num_cores * sizeof(thread_data_t));

    for (long i = 0; i < num_cores; i++) {
        thread_data[i].core_id = (int)i;
        thread_data[i].dmips_result = 0.0;
        thread_data[i].duration_seconds = (long)durationSeconds;
    }

    for (long i = 0; i < num_cores; i++) {
        pthread_create(&threads[i], NULL, benchmark_thread, &thread_data[i]);
        usleep(10000);
    }

    double total_dmips = 0.0;
    for (long i = 0; i < num_cores; i++) {
        pthread_join(threads[i], NULL);
        total_dmips += thread_data[i].dmips_result;
    }

    free(threads);
    free(thread_data);
    return total_dmips;
}

JNIEXPORT jdouble JNICALL
Java_com_example_dmips_DhrystoneJNI_runDhrystoneOnCore(JNIEnv *env, jclass clazz,
                                                       jint coreId, jlong durationSeconds)
{
    thread_data_t data;
    data.core_id = (int)coreId;
    data.dmips_result = 0.0;
    data.duration_seconds = (long)durationSeconds;

    pthread_t thread;
    pthread_create(&thread, NULL, benchmark_thread, &data);
    pthread_join(thread, NULL);

    return data.dmips_result;
}

JNIEXPORT jint JNICALL
Java_com_example_dmips_DhrystoneJNI_getCpuCoreCount(JNIEnv *env, jclass clazz)
{
    long count = sysconf(_SC_NPROCESSORS_CONF);
    return (jint)(count > 0 ? count : 1);
}
