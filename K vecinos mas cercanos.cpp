#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include<time.h>
#include<math.h>
#include<ctype.h>

#define TAM 150
// como puedo verificar que esta leyendo correctamente los puntos 
struct Punto {
    float distancia; 
    float *coordenadas;
    char clase[TAM];  
    int indice; // índice para la distancia 
};

void mezclarPuntos(struct Punto *puntos, int ctPuntos) 
{
    for (int i = ctPuntos - 1; i > 0; i--) 
	{
        int j = rand() % ctPuntos; // Generar un índice aleatorio
        // Intercambiar puntos[i] y puntos[j]
        struct Punto temp = puntos[i];
        puntos[i] = puntos[j];
        puntos[j] = temp;
    }
}

void almacenar(FILE *ap, int *ctP, struct Punto *pts, int dimension) 
{
    char cadena[TAM]; 
    char *coma;
    int claseAlFinal = 1; // 1 significa que la clase está al final, 0 significa al principio.

    // Verificar si la clase está al principio o al final:
    if (fgets(cadena, TAM, ap) != NULL) {
        cadena[strcspn(cadena, "\n")] = '\0';
        char *primero = strtok(cadena, ",");
        char *ultimo = NULL;
        while (primero != NULL) {
            ultimo = primero;
            primero = strtok(NULL, ",");
        }
        rewind(ap);

        // Verificar si el último elemento es numérico
        if (atof(ultimo) != 0 || strcmp(ultimo, "0") == 0) { // Clase no es al final si es numérico
            claseAlFinal = 0;
        }
    }

    //printf("Clase está al %s del dataset.\n", claseAlFinal ? "final" : "principio");

    // Procesar archivo
    while (fgets(cadena, TAM, ap) != NULL) {
        cadena[strcspn(cadena, "\n")] = '\0'; // Remover salto de línea
        coma = strtok(cadena, ",");
        
        if (!claseAlFinal) {
            // Leer la clase al principio
            if (coma != NULL) {
                strcpy(pts[*ctP].clase, coma);
                coma = strtok(NULL, ",");
            }
        }
        
        // Leer las coordenadas
        for (int i = 0; i < dimension; i++) {
            if (coma != NULL) {
                pts[*ctP].coordenadas[i] = atof(coma); // Convertir a float
                coma = strtok(NULL, ",");
            }
        }
        
        if (claseAlFinal && coma != NULL) {
            // Leer la clase al final
            strcpy(pts[*ctP].clase, coma);
        }

        // Verificar si la clase es un número y convertirla si es necesario
        if (isdigit(pts[*ctP].clase[0]) || (pts[*ctP].clase[0] == '-' && isdigit(pts[*ctP].clase[1]))) {
            // Si es un número, puedes almacenarlo como un entero o flotante
            // Aquí simplemente lo convertimos a entero y lo almacenamos como string
            sprintf(pts[*ctP].clase, "%d", atoi(pts[*ctP].clase));
        }

        pts[*ctP].indice = *ctP; 
        (*ctP)++;
    }
    
    /* Imprimir los puntos leídos
	//printf("Puntos leídos:\n");
	for (int i = 0; i < *ctP; i++) 
	{
    	printf("Punto %d: ", i);
    	for (int j = 0; j < dimension; j++) 
		{
        	printf("%.2f ", pts[i].coordenadas[j]);
    	}
    	printf("Clase: %s\n", pts[i].clase);
	}
	*/
}

void contarClases(struct Punto *puntos, int ctPuntos, int *ctClases, char clases[TAM][TAM]) 
{
    for(int i = 0; i < ctPuntos; i++) {
        bool encontro = false;
        for(int j = 0; j < *ctClases; j++) {
            if(strcmp(clases[j], puntos[i].clase) == 0) { // Cambiar strcpy por strcmp
                encontro = true;
                break;
            }
        }
        if(!encontro && *ctClases < TAM) {
            strcpy(clases[*ctClases], puntos[i].clase);
            (*ctClases)++;    
        } 
    }
}

int NumCoordenadas(FILE *ap, struct Punto *puntos, struct Punto *prueba) 
{
    char cadena[TAM];
    int dimension = 0;
    
    if (fgets(cadena, TAM, ap) != NULL) {
        cadena[strcspn(cadena, "\n")] = '\0';
        char *coma = strtok(cadena, ",");
        char *ultimo = NULL;
        
        while (coma != NULL) {
            ultimo = coma;
            dimension++;
            coma = strtok(NULL, ",");
        }

        if (!isdigit(ultimo[0])) {
            dimension--; // Ajustar si la última columna no es numérica
        }

        // Asignar memoria para las coordenadas
        for (int i = 0; i < TAM; i++) {
            puntos[i].coordenadas = (float *)malloc(dimension * sizeof(float));
            prueba[i].coordenadas = (float *)malloc(dimension * sizeof(float));
        }
    }
    
    return dimension; 
}

void dividirDatos(FILE *e, FILE *p, struct Punto *puntos, int ctPuntos, int ctClases, int dimension) 
{	
    // Lista de clases únicas
    char clases[ctClases][100]; 
    int contadores[ctClases];
    int entrenados[ctClases];
    int entrenaPorClase[ctClases];
    memset(contadores, 0, sizeof(contadores));
    memset(entrenados, 0, sizeof(entrenados));

    // Identificar clases únicas
    int clasesIdentificadas = 0;
    for (int i = 0; i < ctPuntos; i++) 
	{
        int encontrada = 0;
        for (int j = 0; j < clasesIdentificadas; j++) 
		{
            if (strcmp(puntos[i].clase, clases[j]) == 0) 
			{
                encontrada = 1;
                break;
            }
        }
        if (!encontrada) 
		{
            strcpy(clases[clasesIdentificadas++], puntos[i].clase);
        }
    }

    // Contar puntos por clase
    for (int i = 0; i < ctPuntos; i++) 
	{
        for (int j = 0; j < clasesIdentificadas; j++) 
		{
            if (strcmp(puntos[i].clase, clases[j]) == 0) 
			{
                contadores[j]++;
                break;
            }
        }
    }

    // Calcular puntos para entrenamiento por clase
    for (int i = 0; i < clasesIdentificadas; i++) 
	{
        entrenaPorClase[i] = contadores[i] * 0.8; // 80% para entrenamiento
    }

    // Dividir puntos
    for (int i = 0; i < ctPuntos; i++) 
	{
        for (int j = 0; j < clasesIdentificadas; j++) 
		{
            if (strcmp(puntos[i].clase, clases[j]) == 0) 
			{
                if (entrenados[j] < entrenaPorClase[j]) 
				{
                    // Escribir en entrenamiento
                    for (int k = 0; k < dimension; k++) 
					{
                        fprintf(e, "%.2f", puntos[i].coordenadas[k]);
                        if (k < dimension - 1) 
						{
                            fprintf(e, ",");
                        }
                    }
                    fprintf(e, ",%s\n", puntos[i].clase);
                    entrenados[j]++;
                } 
				else 
				{
                    // Escribir en prueba
                    for (int k = 0; k < dimension; k++) 
					{
                        fprintf(p, "%.2f", puntos[i].coordenadas[k]);
                        if (k < dimension - 1) 
						{
                            fprintf(p, ",");
                        }
                    }
                    fprintf(p, ",%s\n", puntos[i].clase);
                }
                break;
            }
        }
    }
}

float DistanciaRecursiva(struct Punto *p1, struct Punto *p2, int dimension, int index, int *ct) 
{
    // Caso base: si hemos alcanzado el índice de dimensión
    if (index == dimension) 
    {
    	(*ct)++; 
    	(*ct)++; 
        return 0.0; // No hay más dimensiones que procesar
    }
    
    // Calcular la distancia para la dimensión actual y sumar recursivamente
    float distanciaActual = pow(p1->coordenadas[index] - p2->coordenadas[index], 2); (*ct)++; 
    return distanciaActual + DistanciaRecursiva(p1, p2, dimension, index + 1, ct); (*ct)++; 
}

float calcularDistancia(struct Punto *p1, struct Punto *p2, int dimension, int *ct) 
{
    return sqrt(DistanciaRecursiva(p1, p2, dimension, 0, ct)); // Llamada inicial con índice 0
}

int comparar(const void *a, const void *b, int *ct) //comparar distancias
{
    struct Punto *p1 = (struct Punto *)a; (*ct)++; 
    struct Punto *p2 = (struct Punto *)b; (*ct)++; 
    return (p1->distancia > p2->distancia) - (p1->distancia < p2->distancia); (*ct)++;  // Orden ascendente
}

void clasificarPuntos(struct Punto *puntos, int ctPuntos, struct Punto *prueba, int ctPrueba, int k, char clases[TAM][TAM], int dimension, int *ct) 
{
    int errores = 0; (*ct)++;
    int ctClases[TAM] = {0}; (*ct)++;
    
    (*ct)++;
    (*ct)++;
    for(int i = 0; i < ctPrueba; i++) 
    {
    	(*ct)++;
        //printf("Clasificando punto de prueba %d: \n", i + 1);
        
        // Array para almacenar distancias y clases
        (*ct)++;
        (*ct)++;
        for(int j = 0; j < ctPuntos; j++) 
        {
        	(*ct)++;
        	(*ct)++;
            puntos[j].distancia = calcularDistancia(&prueba[i], &puntos[j],dimension, ct);
            printf("Distancia al punto de entrenamiento %d: %.2f\n", j + 1, puntos[j].distancia);
           (*ct)++;
        }
        (*ct)++;
       // printf("\n");
        
        mezclarPuntos(puntos, ctPuntos); (*ct)++;
        
        /*printf("Puntos ordenados por distancia:\n");
		for (int j = 0; j < k; j++) 
		{
    		printf("Vecino %d: Distancia: %.2f, Clase: %s\n", j + 1, puntos[j].distancia, puntos[j].clase);
		}
        */
        
        // Resetear contadores de clases
        memset(ctClases, 0, sizeof(ctClases)); (*ct)++;

        // Contar clases de los k vecinos más cercanos
        (*ct)++;
        (*ct)++;
        for(int j = 0; j < k; j++)
        {
        	(*ct)++;
        	(*ct)++;
        	(*ct)++;
            for(int l = 0; l < TAM; l++)
            {
            	(*ct)++;
                if(strcmp(puntos[j].clase, clases[l]) == 0)
                {
                	(*ct)++;
                    ctClases[l]++; (*ct)++;
                //	printf("Vecino %d pertenece a la clase '%s'. Contador: %d\n", j + 1, puntos[j].clase, ctClases[l]);
                    break; (*ct)++;
                }     
				(*ct)++;       
            }
            (*ct)++;
        }
        (*ct)++;
        
		 // Determinar la clase predicha
		int clasePredichaIndex = 0; (*ct)++;
		(*ct)++;
		(*ct)++;
		for(int j = 1; j < TAM; j++)
		{
			(*ct)++;
    		if(ctClases[j] > ctClases[clasePredichaIndex])
    		{
    			(*ct)++;
    			(*ct)++;
        		clasePredichaIndex = j; 
    		}
    		(*ct)++;
    		(*ct)++;
		}
		(*ct)++;

		// Comparar la clase predicha con la clase real
		if(strcmp(clases[clasePredichaIndex], prueba[i].clase) != 0)
		{
			(*ct)++;
			(*ct)++;
    		errores++; 
		}  
		(*ct)++;
    }
    
    float porcentajeError = (float)errores / ctPrueba * 100; (*ct)++;
    printf("Porcentaje de error: %.2f%%\n", porcentajeError); (*ct)++;
}

void principal() 
{
    int ctPuntos = 0; 
    int ctClases = 0; 
    int ctPrueba = 0;
    int ct = 0; 
    int k = 3; 
    
    char clases[TAM][TAM];
    
    struct Punto puntos[TAM]; 
    struct Punto prueba[TAM];
    
    srand(time(NULL));
    
    FILE *ap = fopen("iris.data", "r"); // o wine.data 
    FILE *e = fopen("Entrenamiento.csv", "w");  
    FILE *p = fopen("Prueba.csv", "w"); 
    
    if (ap == NULL || e == NULL || p == NULL) {
        printf("Error al abrir algún archivo"); 
        return; 
    }
	
	int dimension = NumCoordenadas(ap, puntos, prueba);
	
	rewind(ap);
    almacenar(ap, &ctPuntos, puntos, dimension); 
    contarClases(puntos, ctPuntos, &ctClases, clases);
    dividirDatos(e, p, puntos, ctPuntos, ctClases, dimension);

    fclose(e); 
    fclose(p);
    
    FILE *apP = fopen("Prueba.csv", "r");
    if (apP == NULL) {
        printf("Error al abrir el archivo de prueba para lectura");
        return;
    }
    ctClases = 0;
    rewind(apP);
        
    almacenar(apP, &ctPrueba, prueba, dimension);
    clasificarPuntos(puntos, ctPuntos, prueba, ctPrueba, k, clases, dimension, &ct); 
    
    for(int i=0; i< TAM; i++)
    {
    	free(puntos[i].coordenadas);
    	free(prueba[i].coordenadas);
	}
	FILE *ar = fopen("APOSTERIORIESTESI.csv","w");
	
	
    
    fclose(ap); 
    fclose(apP);
}

int main() 
{
    principal(); 
    return 0; 
}

