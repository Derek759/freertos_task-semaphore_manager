#include <stdio.h>
#include <stdlib.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

SemaphoreHandle_t xBinarySemaphore1 = NULL;
SemaphoreHandle_t xBinarySemaphore2 = NULL;
SemaphoreHandle_t xBinarySemaphore3 = NULL;

void Task1(void *pvParameters)
{
    int vez = 1; // alterna entre semáforos
    while (1)
    {
        if(vez == 1) 
        {
            xSemaphoreGive(xBinarySemaphore1); // Libera o semáforo 1
            vez = 2; // Alterna para o semáforo 2
        } else if (vez == 2)
        {
            xSemaphoreGive(xBinarySemaphore2); // Libera o semáforo 2
            vez = 3; // Alterna para o semáforo 1
        } else if (vez == 3)
        {
            xSemaphoreGive(xBinarySemaphore3); // Libera o semáforo 2
            vez = 1; // Alterna para o semáforo 1
        }
        vTaskDelay(pdMS_TO_TICKS(1000)); // Delay de 1 segundo
    }
}

void Task2(void *pvParameters)
{
    while (1) 
    {
        if(xSemaphoreTake(xBinarySemaphore1, portMAX_DELAY) == pdTRUE) 
        {
            int value;
            printf("[Tarefa 1] Executou - Derek\n");
        }
        vTaskDelay(pdMS_TO_TICKS(1)); // Delay de 1 milisegundo
    }
}

void Task3(void *pvParameters)
{
    while (1) 
    {
        if(xSemaphoreTake(xBinarySemaphore2, portMAX_DELAY) == pdTRUE) 
        {
            int value;
            printf("[Tarefa 2] Executou - Derek\n");
        }
        vTaskDelay(pdMS_TO_TICKS(1)); // Delay de 1 milisegundo
    }
}

void Task4(void *pvParameters)
{
    while (1) 
    {
        if(xSemaphoreTake(xBinarySemaphore3, portMAX_DELAY) == pdTRUE) 
        {
            int value;
            printf("[Tarefa 3] Executou - Derek\n");
        }
        vTaskDelay(pdMS_TO_TICKS(1)); // Delay de 1 milisegundo
    }
}

void app_main(void)
{

    xBinarySemaphore1 = xSemaphoreCreateBinary(); // Cria um semáforo binário
    xBinarySemaphore2 = xSemaphoreCreateBinary(); // Cria um semáforo binário    
    xBinarySemaphore3 = xSemaphoreCreateBinary(); // Cria um semáforo binário    

    if (xBinarySemaphore1 == NULL && xBinarySemaphore2 == NULL && xBinarySemaphore3 == NULL) 
    {
        printf("Falha ao criar semáforo binário\n");
        return;
    }

    xTaskCreate(Task1, // Função da task
                "Task1", // Nome da task
                2048, // Stack size em bytes
                NULL, // Parâmetros da task
                5, // Prioridade da task
                NULL /* Handle da task (opcional) */ );

    xTaskCreate(Task2, // Função da task
                "Task2", // Nome da task
                2048, // Stack size em bytes
                NULL, // Parâmetros da task
                5, // Prioridade da task
                NULL /* Handle da task (opcional) */ );

    xTaskCreate(Task3, // Função da task
                "Task3", // Nome da task
                2048, // Stack size em bytes
                NULL, // Parâmetros da task
                5, // Prioridade da task
                NULL /* Handle da task (opcional) */ );
    xTaskCreate(Task4, // Função da task
                "Task4", // Nome da task
                2048, // Stack size em bytes
                NULL, // Parâmetros da task
                5, // Prioridade da task
                NULL /* Handle da task (opcional) */ );

}