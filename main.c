/*
    Universidad de las Américas (UDLA)
    Carrera: Ingeniería de Software
    Materia: Programación 1 [cite: 292]
    Proyecto: Gestión de Calificaciones Multidimensional 
    Autores: Kevin Alexander Egas Pozo,
             Cesar Yunga,
             Christian Fiallos,
             Jardi Caseres,
*/

/*
    HISTORIAL DE CAMBIOS:
    2026-04-07   KEP   Creacion de Repositorio y main.c
*/

#include <stdio.h>

int main() {
    // ==========================================
    // 1. DECLARACIÓN DE CONSTANTES Y VARIABLES
    // ==========================================
    const int ESTUDIANTES = 5; // [cite: 308]
    const int ASIGNATURAS = 3; // [cite: 308]

    // Matriz de datos ingresados [Filas=Estudiantes][Columnas=Asignaturas] 
    float notas[5][3]; 

    // Matriz de resultados por Estudiante [Promedio, Max, Min]
    float statsEstudiantes[5][3]; 

    // Matriz de resultados por Asignatura [Promedio, Max, Min, Aprobados]
    float statsAsignaturas[3][4]; 

    int i, j; 
    float suma; 

    // ==========================================
    // 2. INGRESO DE DATOS Y VALIDACIÓN ROBUSTA
    // ==========================================
    printf("--- REGISTRO DE CALIFICACIONES ---\n");
    for (i = 0; i < ESTUDIANTES; i++) {
        printf("\nEstudiante %d:\n", i + 1);
        for (j = 0; j < ASIGNATURAS; j++) {
            while (1) { // Bucle de validación para cada nota 
                printf("  Asignatura %d (0-10): ", j + 1);
                
                // 1. Validar que la entrada sea un número (evita bucle infinito)
                if (scanf("%f", &notas[i][j]) != 1) {
                    printf("  [ERROR] Entrada no valida. Usa numeros y el punto '.' para decimales.\n");
                    while(getchar() != '\n'); // Limpia el buffer de entrada
                    continue; 
                }

                // 2. Validar rango de la nota 
                if (notas[i][j] >= 0.0 && notas[i][j] <= 10.0) {
                    break; // Nota válida, sale del while
                } else {
                    printf("  [ERROR] La nota debe estar entre 0 y 10.\n");
                }
            }
        }
    }

    // ==========================================
    // 3. PROCESAMIENTO: CÁLCULOS POR ESTUDIANTE
    // ==========================================
    // Se ejecuta DESPUÉS de llenar toda la matriz de notas 
    for (i = 0; i < ESTUDIANTES; i++) {
        suma = 0;
        float max = notas[i][0];
        float min = notas[i][0];

        for (j = 0; j < ASIGNATURAS; j++) {
            suma += notas[i][j]; // 
            if (notas[i][j] > max) max = notas[i][j]; // 
            if (notas[i][j] < min) min = notas[i][j]; // 
        }
        statsEstudiantes[i][0] = suma / ASIGNATURAS; // Promedio
        statsEstudiantes[i][1] = max;
        statsEstudiantes[i][2] = min;
    }

    // ==========================================
    // 4. PROCESAMIENTO: CÁLCULOS POR ASIGNATURA
    // ==========================================
    for (j = 0; j < ASIGNATURAS; j++) {
        suma = 0;
        float maxAsig = notas[0][j];
        float minAsig = notas[0][j];
        int aprobados = 0;

        for (i = 0; i < ESTUDIANTES; i++) {
            suma += notas[i][j]; // 
            if (notas[i][j] > maxAsig) maxAsig = notas[i][j]; // 
            if (notas[i][j] < minAsig) minAsig = notas[i][j]; // 
            if (notas[i][j] >= 6.0) aprobados++; // Nota aprobatoria >= 6 
        }
        statsAsignaturas[j][0] = suma / ESTUDIANTES; // Promedio por materia
        statsAsignaturas[j][1] = maxAsig;
        statsAsignaturas[j][2] = minAsig;
        statsAsignaturas[j][3] = (float)aprobados;
    }

    // ==========================================
    // 5. SALIDA DE DATOS ESTRUCTURADA
    // ==========================================
    printf("\n\n===============================================");
    printf("\n          REPORTE FINAL DE NOTAS");
    printf("\n===============================================");

    printf("\n\nPROMEDIOS Y RANGOS POR ESTUDIANTE:");
    for (i = 0; i < ESTUDIANTES; i++) {
        printf("\nEstudiante %d -> Prom: %.2f | Max: %.1f | Min: %.1f", 
                i + 1, statsEstudiantes[i][0], statsEstudiantes[i][1], statsEstudiantes[i][2]);
    }

    printf("\n\nESTADISTICAS POR ASIGNATURA:");
    for (j = 0; j < ASIGNATURAS; j++) {
        int total_aprob = (int)statsAsignaturas[j][3];
        printf("\nAsig %d -> Prom: %.2f | Max: %.1f | Min: %.1f | Aprobados: %d | Reprobados: %d", 
                j + 1, statsAsignaturas[j][0], statsAsignaturas[j][1], 
                statsAsignaturas[j][2], total_aprob, ESTUDIANTES - total_aprob);
    }
    
    printf("\n\n===============================================\n");
    return 0;
}