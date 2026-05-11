#include <stdio.h>
#include <string.h>

int registrarMaterial(char material[][20], int stockMaterial[], int contm);
int registrarProducto(char producto[][20], char material[][20], int cantidad[][5], float tiempo[], int contp, int contm);

void editarProducto(char producto[][20], char material[][20], int cantidad[][5], float tiempo[], int contp, int contm);

int eliminarProducto(char producto[][20], int cantidad[][5], float tiempo[], int contp, int contm);

void verRequerimientos(char producto[][20], char material[][20], int cantidad[][5], float tiempo[], int stockMaterial[], int contp, int contm);

void calcularViabilidad(char producto[][20], char material[][20], int cantidad[][5], float tiempo[], int stockMaterial[], int contp, int contm);

int main()
{
    int opc = 0;
    int contp = 0, contm = 0;

    char producto[5][20], material[5][20];

    int stockMaterial[5];
    int cantidad[5][5] = {0};

    float tiempo[5];

    do
    {
        printf("\n============PRODUCCION DE COMPONENTES ELECTRONICOS============\n");
        printf("1. Registrar Material.\n");
        printf("2. Registrar Producto.\n");
        printf("3. Editar Producto.\n");
        printf("4. Eliminar Producto.\n");
        printf("5. Ver requerimientos.\n");
        printf("6. Calcular viabilidad de produccion.\n");
        printf("7. Salir.\n");
        printf(">> ");

        scanf("%d", &opc);

        switch (opc)
        {
        case 1:

            contm =
            registrarMaterial(material, stockMaterial, contm);

            break;

        case 2:

            contp =
            registrarProducto(producto, material, cantidad, tiempo, contp, contm);

            break;

        case 3:

            editarProducto(producto, material, cantidad, tiempo, contp, contm);

            break;

        case 4:

            contp =
            eliminarProducto(producto, cantidad, tiempo, contp, contm);

            break;

        case 5:

            verRequerimientos(producto, material, cantidad, tiempo, stockMaterial, contp, contm);

            break;

        case 6:

            calcularViabilidad(producto, material, cantidad, tiempo, stockMaterial, contp, contm);

            break;

        case 7:

            printf("Hasta la proxima...\n");

            break;

        default:

            printf("Opcion invalida.\n");

            break;
        }

    } while (opc != 7);

    return 0;
}

int registrarMaterial(char material[][20], int stockMaterial[], int contm)
{
    int len;

    if (contm >= 5)
    {
        printf("Maximo permitido de 5 materiales.\n");
        return contm;
    }

    printf("Ingrese el nombre del material: ");
    getchar();
    fgets(material[contm], 20, stdin);

    len = strlen(material[contm]) - 1;
    material[contm][len] = '\0';

    do
    {
        printf("Ingrese el stock del material: ");
        scanf("%d", &stockMaterial[contm]);

        if (stockMaterial[contm] < 0)
        {
            printf("Dato invalido.\n");
        }

    } while (stockMaterial[contm] < 0);

    contm++;

    return contm;
}

int registrarProducto(char producto[][20], char material[][20], int cantidad[][5], float tiempo[], int contp, int contm)
{
    int len, opc2, cant, opc3;

    if (contp >= 5)
    {
        printf("Maximo permitido de 5 productos.\n");
        return contp;
    }

    if (contm == 0)
    {
        printf("Primero debe registrar materiales.\n");
        return contp;
    }

    printf("Ingrese el nombre del producto: ");
    getchar();
    fgets(producto[contp], 20, stdin);

    len = strlen(producto[contp]) - 1;
    producto[contp][len] = '\0';

    do
    {
        printf("Ingrese el tiempo de fabricacion por unidad (horas): ");
        scanf("%f", &tiempo[contp]);

        if (tiempo[contp] <= 0)
        {
            printf("Dato invalido.\n");
        }

    } while (tiempo[contp] <= 0);

    do
    {
        do
        {
            printf("Seleccione el material requerido:\n");

            for (int i = 0; i < contm; i++)
            {
                printf("%d. %s\n", i + 1, material[i]);
            }

            printf(">> ");
            scanf("%d", &opc2);

            if (opc2 <= 0 || opc2 > contm)
            {
                printf("Opcion invalida.\n");
            }

        } while (opc2 <= 0 || opc2 > contm);

        opc2--;

        do
        {
            printf("Ingrese la cantidad de %s necesaria: ", material[opc2]);
            scanf("%d", &cant);

            if (cant < 0)
            {
                printf("Cantidad invalida.\n");
            }

        } while (cant < 0);

        cantidad[contp][opc2] += cant;

        do
        {
            printf("Desea agregar otro material? SI = 1 | NO = 0\n");
            scanf("%d", &opc3);

        } while (opc3 != 0 && opc3 != 1);

    } while (opc3 != 0);

    contp++;

    return contp;
}

void editarProducto(char producto[][20], char material[][20], int cantidad[][5], float tiempo[], int contp, int contm)
{
    char buscar[20];
    int encontrado = -1;
    int opcedit2, opcedit3;
    int len;

    if (contp == 0)
    {
        printf("No existen productos registrados.\n");
        return;
    }

    printf("Ingrese el nombre del producto que desea editar: ");
    getchar();
    fgets(buscar, 20, stdin);

    len = strlen(buscar) - 1;
    buscar[len] = '\0';

    for (int i = 0; i < contp; i++)
    {
        if (strcmp(producto[i], buscar) == 0)
        {
            encontrado = i;
            break;
        }
    }

    if (encontrado == -1)
    {
        printf("Producto no encontrado.\n");
        return;
    }

    printf("1. Nombre\n");
    printf("2. Tiempo\n");
    printf("3. Materiales\n");
    printf(">> ");
    scanf("%d", &opcedit2);

    switch (opcedit2)
    {
    case 1:

        printf("Nuevo nombre: ");
        getchar();
        fgets(producto[encontrado], 20, stdin);

        len = strlen(producto[encontrado]) - 1;
        producto[encontrado][len] = '\0';

        break;

    case 2:

        do
        {
            printf("Nuevo tiempo: ");
            scanf("%f", &tiempo[encontrado]);

            if (tiempo[encontrado] <= 0)
            {
                printf("Dato invalido.\n");
            }

        } while (tiempo[encontrado] <= 0);

        break;

    case 3:

        printf("Seleccione el material:\n");

        for (int i = 0; i < contm; i++)
        {
            printf("%d. %s\n", i + 1, material[i]);
        }

        scanf("%d", &opcedit3);

        if (opcedit3 <= 0 || opcedit3 > contm)
        {
            printf("Material invalido.\n");
            return;
        }

        opcedit3--;

        do
        {
            printf("Nueva cantidad: ");
            scanf("%d", &cantidad[encontrado][opcedit3]);

            if (cantidad[encontrado][opcedit3] < 0)
            {
                printf("Cantidad invalida.\n");
            }

        } while (cantidad[encontrado][opcedit3] < 0);

        break;

    default:

        printf("Opcion invalida.\n");

        break;
    }
}

int eliminarProducto(char producto[][20], int cantidad[][5], float tiempo[], int contp, int contm)
{
    char buscar[20];
    int encontrado = -1;
    int len;

    if (contp == 0)
    {
        printf("No existen productos registrados.\n");
        return contp;
    }

    printf("Ingrese el nombre del producto que desea eliminar: ");
    getchar();
    fgets(buscar, 20, stdin);

    len = strlen(buscar) - 1;
    buscar[len] = '\0';

    for (int i = 0; i < contp; i++)
    {
        if (strcmp(producto[i], buscar) == 0)
        {
            encontrado = i;
            break;
        }
    }

    if (encontrado == -1)
    {
        printf("Producto no encontrado.\n");
        return contp;
    }

    for (int i = encontrado; i < contp - 1; i++)
    {
        strcpy(producto[i], producto[i + 1]);

        tiempo[i] = tiempo[i + 1];

        for (int j = 0; j < contm; j++)
        {
            cantidad[i][j] = cantidad[i + 1][j];
        }
    }

    contp--;

    printf("Producto eliminado.\n");

    return contp;
}

void verRequerimientos(char producto[][20], char material[][20], int cantidad[][5], float tiempo[], int stockMaterial[], int contp, int contm)
{
    printf("\n=====================REQUERIMIENTOS=====================\n");

    printf("#\tNOMBRE\t\tTIEMPO\t");

    for (int i = 0; i < contm; i++)
    {
        printf("%s\t", material[i]);
    }

    printf("\n");

    for (int i = 0; i < contp; i++)
    {
        printf("%d\t%s\t\t%.2f\t",
               i + 1,
               producto[i],
               tiempo[i]);

        for (int j = 0; j < contm; j++)
        {
            printf("%d\t", cantidad[i][j]);
        }

        printf("\n");
    }

    printf("\n===========STOCK DE MATERIALES===========\n");

    for (int i = 0; i < contm; i++)
    {
        printf("%s: %d\n", material[i], stockMaterial[i]);
    }
}

void calcularViabilidad(char producto[][20], char material[][20], int cantidad[][5], float tiempo[], int stockMaterial[], int contp, int contm)
{
    int demanda[5];

    int recursosNecesarios[5] = {0};

    int viable = 1;

    float tiempoTotal = 0;
    float tiempoDisponible;

    if (contp == 0)
    {
        printf("No existen productos registrados.\n");
        return;
    }

    printf("\n===========DEMANDA DE PRODUCTOS===========\n");

    for (int i = 0; i < contp; i++)
    {
        do
        {
            printf("Ingrese la demanda de %s: ", producto[i]);
            scanf("%d", &demanda[i]);

            if (demanda[i] < 0)
            {
                printf("Dato invalido.\n");
            }

        } while (demanda[i] < 0);
    }

    printf("Ingrese el tiempo total disponible: ");
    scanf("%f", &tiempoDisponible);

    for (int i = 0; i < contp; i++)
    {
        tiempoTotal = tiempoTotal + (demanda[i] * tiempo[i]);
    }

    for (int j = 0; j < contm; j++)
    {
        for (int i = 0; i < contp; i++)
        {
            recursosNecesarios[j] = recursosNecesarios[j] + (cantidad[i][j] * demanda[i]);
        }
    }

    printf("\n===========RESULTADOS===========\n");

    printf("Tiempo total requerido: %.2f horas\n", tiempoTotal);

    if (tiempoTotal > tiempoDisponible)
    {
        printf("No hay suficiente tiempo de produccion.\n");
        viable = 0;
    }

    printf("\nRecursos necesarios:\n");

    for (int i = 0; i < contm; i++)
    {
        printf("%s: %d / Stock disponible: %d\n", material[i], recursosNecesarios[i], stockMaterial[i]);

        if (recursosNecesarios[i] > stockMaterial[i])
        {
            printf("No hay suficiente %s\n", material[i]);
            viable = 0;
        }
    }

    printf("\n");

    if (viable == 1)
    {
        printf("La fabrica SI puede cumplir con la demanda.\n");
    }
    else
    {
        printf("La fabrica NO puede cumplir con la demanda.\n");
    }
}