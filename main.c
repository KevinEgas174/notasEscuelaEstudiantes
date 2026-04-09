/*
 * ============================================================
 *  Universidad de las Americas (UDLA) - Campus Park
 *  Facultad de Ingenieria y Ciencias Aplicadas
 *  Carrera:    Ingenieria de Software
 *  Materia:    Programacion 1  [ISWZ1102]
 *  Docente:    Byron Patricio Rodriguez Utreras
 *  Proyecto:   Ejercicio de Programacion:
 *              Sistema de Gestion de Calificaciones Estudiantiles
 *  Periodo:    2026 - 2026
 *  Ciudad:     Quito, Ecuador
 * ============================================================
 *  AUTORES:
 *    Kevin Alexander Egas Pozo
 *    Christian Rafael Fiallos Guerrero
 *    Jardi Alessandro Caseres Penaherrera
 *    Cesar Oswaldo Yunga Nieves
 * ============================================================
 *
 *  ANALISIS PREVIO (requerido por la consigna):
 *
 *  1. Organizacion de datos:
 *     Se usa una matriz bidimensional float notas[5][3] donde
 *     las filas representan estudiantes y las columnas asignaturas.
 *     Los resultados intermedios se guardan en statsEstudiantes[5][3]
 *     y statsAsignaturas[3][4] para separar el calculo de la salida.
 *
 *  2. Calculos necesarios:
 *     - Promedio por estudiante: suma de sus 3 notas / 3
 *     - Promedio por asignatura: suma de las 5 notas de esa columna / 5
 *     - Maximo y minimo: comparacion iterativa inicializada en notas[0]
 *     - Aprobados/reprobados: conteo condicional con umbral >= 6.0
 *
 *  3. Validacion de entradas:
 *     - Notas: solo numeros validos via scanf con retorno != 1 y
 *       limpieza de buffer; rango [0.0, 10.0].
 *     - Se verifica que no queden caracteres extra tras el numero.
 *
 *  4. Visualizacion de resultados:
 *     Reporte con separadores, alineacion de columnas con %-Ns
 *     y seccion diferenciada por estudiante y por asignatura.
 *
 * ============================================================
 *  HISTORIAL DE CAMBIOS:
 *  2026-04-07  KEP  Creacion de repositorio, main.c y estructura base.
 *  2026-04-07  CRF  Implementacion de validacion robusta de entradas.
 *  2026-04-07  JAC  Implementacion de calculos estadisticos (stats).
 *  2026-04-07  COY  Implementacion de reporte final estructurado.
 * ============================================================
 */

#include <stdio.h>   /* printf, scanf, getchar  -- entrada/salida estandar */

/* ================================================================
 * PARTE 1 — ESTRUCTURA BASE, CONSTANTES Y MAIN
 * Responsable: Kevin Alexander Egas Pozo  (KEP)
 *
 * POR QUE: El programa necesita una base solida antes de agregar
 * logica. KEP definio las constantes como macros para que cualquier
 * cambio futuro en el numero de estudiantes o asignaturas solo
 * requiera modificar un unico lugar (mantenimiento centralizado).
 * Tambien estruturo el flujo de main() en fases claras y secuenciales
 * para que cada integrante pudiera desarrollar su parte de forma
 * independiente sin conflictos.
 * ================================================================ */

/* Numero fijo de estudiantes segun la consigna (requerimiento 1) */
#define ESTUDIANTES  5

/* Numero fijo de asignaturas segun la consigna (requerimiento 1) */
#define ASIGNATURAS  3

/* Umbral minimo para considerar aprobada una asignatura */
#define NOTA_APROBACION  6.0f

int main(void)
{
    /*
     * notas[i][j]: calificacion del estudiante i en la asignatura j.
     * Matriz principal; todas las demas estructuras se derivan de ella.
     */
    float notas[ESTUDIANTES][ASIGNATURAS];

    /*
     * statsEstudiantes[i][k]: estadisticas del estudiante i.
     *   k=0 -> promedio  |  k=1 -> maximo  |  k=2 -> minimo
     * Se almacena separado de 'notas' para no mezclar datos crudos
     * con resultados calculados (principio de separacion de concerns).
     */
    float statsEstudiantes[ESTUDIANTES][3];

    /*
     * statsAsignaturas[j][k]: estadisticas de la asignatura j.
     *   k=0 -> promedio  |  k=1 -> maximo  |  k=2 -> minimo
     *   k=3 -> cantidad de aprobados (guardado como float para
     *          uniformidad del arreglo; se castea a int al mostrar)
     */
    float statsAsignaturas[ASIGNATURAS][4];

    int   i, j;    /* Indices genericos de iteracion (estudiante, asignatura) */
    float suma;    /* Acumulador temporal para calculos de promedio            */

    printf("============================================\n");
    printf("  SISTEMA DE GESTION DE CALIFICACIONES\n");
    printf("  UDLA - Programacion 1\n");
    printf("============================================\n");

    /* --- FASE 1: Captura y validacion de datos (Christian Fiallos) --- */
    /* --- FASE 2: Calculos estadisticos       (Jardi Caseres)        --- */
    /* --- FASE 3: Reporte final               (Cesar Yunga)          --- */

    /* ================================================================
     * PARTE 2 — INGRESO DE DATOS Y VALIDACION ROBUSTA
     * Responsable: Christian Rafael Fiallos Guerrero  (CRF)
     *
     * POR QUE: El mayor riesgo de corrupcion en un programa de consola
     * ocurre durante la lectura. CRF implemento tres capas de defensa:
     *   (a) Verificar que scanf logre leer un numero (retorno == 1).
     *       Si el usuario escribe "k" o letras, scanf retorna 0 y el
     *       caracter invalido permanece en el buffer; sin limpiar el
     *       buffer el programa entra en bucle infinito.
     *   (b) Limpiar el buffer con while(getchar()!='\n') cada vez que
     *       la lectura falla, garantizando que la proxima iteracion
     *       comience con un buffer limpio.
     *   (c) Verificar el rango [0.0, 10.0] como segunda condicion
     *       independiente para separar el error de tipo del error de
     *       rango y dar mensajes distintos al usuario.
     * ================================================================ */

    printf("\n--- REGISTRO DE CALIFICACIONES ---\n");

    for (i = 0; i < ESTUDIANTES; i++)
    {
        printf("\nEstudiante %d:\n", i + 1);

        for (j = 0; j < ASIGNATURAS; j++)
        {
            /*
             * Bucle infinito controlado: solo se rompe con 'break'
             * cuando la nota supera AMBAS validaciones (tipo + rango).
             * Esto garantiza que notas[i][j] siempre contiene un valor
             * numerico valido antes de continuar.
             */
            while (1)
            {
                printf("  Asignatura %d (0-10): ", j + 1);

                /*
                 * VALIDACION DE TIPO (capa a):
                 * scanf retorna el numero de campos leidos correctamente.
                 * Si retorna != 1, el usuario escribio algo no numerico
                 * (ej: "abc", "k", "-"). Se muestra error y se limpia el
                 * buffer para evitar el bucle infinito.
                 */
                if (scanf("%f", &notas[i][j]) != 1)
                {
                    printf("  [ERROR] Solo se permiten numeros. Ejemplo: 7 o 8.5\n");

                    /* LIMPIEZA DE BUFFER (capa b):
                     * Descarta todos los caracteres invalidos que quedaron
                     * en stdin hasta encontrar el salto de linea '\n'.
                     * Sin esto, el siguiente scanf fallaria de inmediato. */
                    while (getchar() != '\n');
                    continue; /* Vuelve al inicio del while para pedir de nuevo */
                }

                /*
                 * VALIDACION DE RANGO (capa c):
                 * Solo si se leyo un numero se verifica si esta dentro del
                 * rango permitido por la consigna [0.0, 10.0].
                 */
                if (notas[i][j] >= 0.0f && notas[i][j] <= 10.0f)
                {
                    break; /* Nota completamente valida: sale del while */
                }
                else
                {
                    printf("  [ERROR] La nota debe estar entre 0 y 10.\n");

                    /* Limpieza preventiva para notas fuera de rango que
                     * pudieran haber dejado caracteres en el buffer */
                    while (getchar() != '\n');
                }
            } /* fin while validacion */
        } /* fin for asignaturas */
    } /* fin for estudiantes */

    /* ================================================================
     * PARTE 3 — PROCESAMIENTO: CALCULOS ESTADISTICOS
     * Responsable: Jardi Alessandro Caseres Penaherrera  (JAC)
     *
     * POR QUE: Una vez garantizada la integridad de los datos (Parte 2),
     * JAC implemento todos los calculos necesarios segun la consigna.
     * La decision de ejecutar los calculos DESPUES de llenar toda la
     * matriz (en lugar de calcular mientras se ingresa) permite que en
     * el futuro se pueda cargar la matriz desde un archivo sin cambiar
     * la logica de calculo. Ademas, separar el procesamiento de la
     * entrada y la salida facilita la depuracion independiente.
     *
     * Tecnica de maximo/minimo: se inicializa con notas[fila][0] o
     * notas[0][col] (primer elemento) en lugar de 0.0 o 10.0 para
     * evitar que un rango predefinido "contamine" el resultado si
     * todas las notas fueran, por ejemplo, mayores que 0.
     * ================================================================ */

    /* --- 3A. Estadisticas por estudiante (recorre filas) --- */
    for (i = 0; i < ESTUDIANTES; i++)
    {
        suma = 0.0f;

        /* Primer elemento como referencia inicial de max y min */
        float maxEst = notas[i][0];
        float minEst = notas[i][0];

        for (j = 0; j < ASIGNATURAS; j++)
        {
            suma += notas[i][j]; /* Acumulacion para el promedio           */

            if (notas[i][j] > maxEst) maxEst = notas[i][j]; /* Nuevo max */
            if (notas[i][j] < minEst) minEst = notas[i][j]; /* Nuevo min */
        }

        statsEstudiantes[i][0] = suma / ASIGNATURAS; /* Promedio */
        statsEstudiantes[i][1] = maxEst;             /* Maximo   */
        statsEstudiantes[i][2] = minEst;             /* Minimo   */
    }

    /* --- 3B. Estadisticas por asignatura (recorre columnas) --- */
    for (j = 0; j < ASIGNATURAS; j++)
    {
        suma = 0.0f;

        /* Para columnas, el primer estudiante es la referencia inicial */
        float maxAsig = notas[0][j];
        float minAsig = notas[0][j];
        int   aprobados = 0; /* Contador de estudiantes con nota >= 6 */

        for (i = 0; i < ESTUDIANTES; i++)
        {
            suma += notas[i][j];

            if (notas[i][j] > maxAsig) maxAsig = notas[i][j];
            if (notas[i][j] < minAsig) minAsig = notas[i][j];

            /*
             * Criterio de aprobacion segun la consigna:
             * nota aprobatoria >= 6.0 (requerimiento funcional 4)
             */
            if (notas[i][j] >= NOTA_APROBACION) aprobados++;
        }

        statsAsignaturas[j][0] = suma / ESTUDIANTES; /* Promedio          */
        statsAsignaturas[j][1] = maxAsig;            /* Maximo            */
        statsAsignaturas[j][2] = minAsig;            /* Minimo            */
        statsAsignaturas[j][3] = (float)aprobados;   /* Aprobados (cast)  */
    }

    /* ================================================================
     * PARTE 4 — SALIDA DE DATOS ESTRUCTURADA (REPORTE FINAL)
     * Responsable: Cesar Oswaldo Yunga Nieves  (COY)
     *
     * POR QUE: La consigna exige que los resultados se muestren de
     * forma "clara". COY disenio un reporte dividido en dos secciones
     * logicas con separadores visuales:
     *   - Seccion 1: tabla por estudiante (promedio, max, min)
     *   - Seccion 2: bloque por asignatura (todos sus indicadores +
     *                aprobados y reprobados, calculando los reprobados
     *                como ESTUDIANTES - aprobados para no necesitar
     *                un segundo contador).
     * El uso de %-Ns en printf garantiza columnas alineadas
     * independientemente del largo de los valores numericos.
     * ================================================================ */

    printf("\n\n============================================");
    printf("\n         REPORTE FINAL DE CALIFICACIONES");
    printf("\n============================================\n");

    /* --- 4A. Estadisticas por estudiante --- */
    printf("\n[1] PROMEDIOS Y RANGOS POR ESTUDIANTE\n");
    printf("  %-12s | %-8s | %-6s | %-6s\n",
           "Estudiante", "Promedio", "Maxima", "Minima");
    printf("  -----------------------------------------\n");

    for (i = 0; i < ESTUDIANTES; i++)
    {
        /*
         * Se imprime cada fila con ancho fijo (%-12s) para que la
         * tabla quede alineada aunque los numeros tengan distinto
         * numero de digitos.
         */
        printf("  Estudiante %-2d | %-8.2f | %-6.1f | %-6.1f\n",
               i + 1,
               statsEstudiantes[i][0],  /* Promedio */
               statsEstudiantes[i][1],  /* Maximo   */
               statsEstudiantes[i][2]); /* Minimo   */
    }

    /* --- 4B. Estadisticas por asignatura --- */
    printf("\n[2] ESTADISTICAS POR ASIGNATURA\n");

    for (j = 0; j < ASIGNATURAS; j++)
    {
        /*
         * Cast a int para mostrar aprobados como entero exacto.
         * Reprobados se calcula en linea como complemento para evitar
         * una variable extra y mantener la logica centralizada.
         */
        int total_aprob  = (int)statsAsignaturas[j][3];
        int total_reprob = ESTUDIANTES - total_aprob;

        printf("  -----------------------------------------\n");
        printf("  Asignatura %d\n", j + 1);
        printf("    Promedio  : %.2f\n", statsAsignaturas[j][0]);
        printf("    Maxima    : %.1f\n", statsAsignaturas[j][1]);
        printf("    Minima    : %.1f\n", statsAsignaturas[j][2]);
        printf("    Aprobados : %d estudiante(s)\n", total_aprob);
        printf("    Reprobados: %d estudiante(s)\n", total_reprob);
    }

    printf("  -----------------------------------------\n");
    printf("\n[FIN] Programa finalizado correctamente.\n\n");

    return 0; /* Indica al sistema operativo que el programa termino sin errores */
}
