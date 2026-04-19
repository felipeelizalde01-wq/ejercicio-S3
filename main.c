/*
Nombre: Felipe Elizalde
Fecha: 2025 - 04 - 19
Descripción: el programa permite gestionar sus notas en tres asignaturas
             Matemáticas, Física y Química. Por cada materia, 
             el sistema guarda 3 calificaciones diferentes para cada estudiante usando matrices.
*/


#include <stdio.h>

int main (int argc, char *argv[]) {

    float cal[5][3][3]={0};
    char nombres[5][20];
    char asignaturas[3][20] = {"Matematicas",
                               "Fisica",
                               "Quimica"};
    int opc=0, opc2=0;

    float promedios[5][3];
    int aux;
    int contAlumnos=0;



    do{
        printf("Seleccione una opcion\n");
        printf("1.Registrar alumno\n");
        printf("2.Registrar calificaciones\n");
        printf("3.Promedio por alumno\n");
        printf("4.Promedio por asignatura\n");
        printf("5.Calificacion mas alta y baja por estudiante\n");
        printf("6.Calificacion mas alta y baja por asignatura\n");
        printf("7.Estudiantes aprobados y reprobados por asginatura\n");
        int validacionOpc;
        do {
            printf(">> ");
            validacionOpc = scanf("%d", &opc);

            if (validacionOpc != 1) {
                getchar();
                printf("Error: Ingrese un valor numerico.\n");
                printf("Seleccione una opcion\n");
                printf("1.Registrar alumno\n");
                printf("2.Registrar calificaciones\n");
                printf("3.Promedio por alumno\n");
                printf("4.Promedio por asignatura\n");
                printf("5.Calificacion mas alta y baja por estudiante\n");
                printf("6.Calificacion mas alta y baja por asignatura\n");
                printf("7.Estudiantes aprobados y reprobados por asginatura\n");
            }
            else if (opc < 1 || opc > 7) {
                printf("Error: Seleccione una opcion valida entre el 1 y el 7.\n");
                printf("Seleccione una opcion\n");
                printf("1.Registrar alumno\n");
                printf("2.Registrar calificaciones\n");
                printf("3.Promedio por alumno\n");
                printf("4.Promedio por asignatura\n");
                printf("5.Calificacion mas alta y baja por estudiante\n");
                printf("6.Calificacion mas alta y baja por asignatura\n");
                printf("7.Estudiantes aprobados y reprobados por asginatura\n");
            }

        } while (opc < 1 || opc > 7 || validacionOpc != 1);

        switch (opc)
        {
            case 1:
                printf("Ingrese el nombre del alumno %d\n",contAlumnos+1);
                getchar();
                fgets(nombres[contAlumnos],20,stdin);
                contAlumnos++;
                break;

            case 2:
                int selA = 0;
                int validacionessel = 0;
                printf("Seleccione el alumno del que desee registrar las calificaciones:\n");
                for (int i = 0; i < contAlumnos; i++)
                {
                    printf("%d.%s",i,nombres[i]);
                }

                int validacionSel;
                do {
                    printf(">> ");
                    validacionSel = scanf("%d", &selA);

                    if (validacionSel != 1) {
                        getchar();
                        printf("Error: Ingrese un valor numerico.\n");
                        for (int i = 0; i < contAlumnos; i++)
                        {
                            printf("%d.%s",i,nombres[i]);
                        }
                    }
                    else if (selA < 0) {
                        printf("Error: No puede ser negativo.\n");
                        for (int i = 0; i < contAlumnos; i++)
                        {
                            printf("%d.%s",i,nombres[i]);
                        }
                    }


                } while (validacionSel != 1 || selA < 0);

                for (int i = 0; i < 3; i++)
                {
                    printf("Ingrese las notas de la materia: %s\n",asignaturas[i]);
                for (int j = 0; j < 3; j++)
                {
                    float aux;
                    int validacion;
                    do {
                        printf("Nota %d: ", j+1);
                        validacion = scanf("%f", &aux);

                        // Limpiamos el búfer si ingresó texto
                        if (validacion == 0) {
                            getchar();
                            printf("Error: Ingrese un valor numerico.\n");
                        } 
                        // Avisamos si ingresó un número negativo
                        else if (aux < 0) {
                            printf("Error: La calificacion no puede ser negativa.\n");
                        }

                    } while (aux < 0 || validacion == 0);

                    // Una vez que sale del do-while, es seguro guardar la nota
                    cal[selA][i][j] = aux;
                    promedios[selA][i] += cal[selA][i][j];
                    promedios[selA][i]/=3;
                }
                }
                break;

            case 3:
                printf("--------------Calificaciones----------------\n");
                printf("%s\t\t%s\t\t%s\t\tNombre\n",asignaturas[0],asignaturas[1],asignaturas[2]);

                for (int i = 0; i < contAlumnos; i++)
                {
                    printf("%.2f\t\t%.2f\t\t%.2f\t\t%s",promedios[i][0],
                                                        promedios[i][1],
                                                        promedios[i][2],
                                                        nombres[i]);
                }

                break;

            case 4:
                printf("--------------Promedio por asignatura----------------\n");
                printf("%s\t\t%s\t\t%s\t\n",asignaturas[0],asignaturas[1],asignaturas[2]);

                float promasig[3] = {0,0,0};

                for (int i = 0; i < contAlumnos; i++)
                {
                    for (int j = 0; j<3; j++)
                    {
                        promasig[j] += promedios[i][j];
                    }
                }
                
                printf("%.2f\t\t%.2f\t\t%.2f", promasig[0]/contAlumnos,
                                               promasig[1]/contAlumnos,
                                               promasig[2]/contAlumnos);
                printf("\n");
            break;
            
            case 5:
                for (int i=0; i<contAlumnos; i++)
                {
                    float max; 
                    float min;

                    //se asume como el maximo
                    max = promedios[i][0];
                    min = promedios[i][0];
                    for (int j=1; j<3; j++)
                    {
                        //se veririfca si el maximo asumido es menor que el otro, en caso de serlo se actualiza la variable al más grande
                        if(promedios[i][j]>max){
                            max = promedios[i][j];
                        }

                        //se veririfca si el minimo asumido es menor que el otro, en caso de serlo se actualiza la variable al más pequeño
                        else if(promedios[i][j]<min){
                            min = promedios[i][j];
                        }

                    }
                    printf("el promedio más alto del alumno %s es: %.2f\n", nombres[i], max);
                    printf("el promedio más bajo del alumno %s es: %.2f\n", nombres[i], min);
                }
            break;

            case 6:
                for (int i=0; i<3; i++)
                {
                    float max; 
                    float min;

                    //se asume como el maximo
                    max = promedios[0][i];
                    min = promedios[0][i];
                    for (int j=1; j<contAlumnos; j++)
                    {
                        //se veririfca si el maximo asumido es menor que el otro, en caso de serlo se actualiza la variable al más grande
                        if(promedios[j][i]>max){
                            max = promedios[j][i];
                        }

                        //se veririfca si el minimo asumido es menor que el otro, en caso de serlo se actualiza la variable al más pequeño
                        else if(promedios[j][i]<min){
                            min = promedios[j][i];
                        }

                    }
                    printf("el promedio más alto de %s es: %.2f\n", asignaturas[i], max);
                    printf("el promedio más bajo %s es: %.2f\n", asignaturas[i], min);
                }
            break;

            case 7:

                for (int i=0; i<3; i++){
                    int apb=0;
                    int rpb=0;

                    for (int j=0; j<contAlumnos; j++){
                        if(promedios[j][i]>=6){
                            apb++;
                        }
                        else{
                            rpb++;
                        }
                    }
                

                    printf("El numero de alumnos aprobados en %s es: %d\n", asignaturas[i], apb);
                    printf("El numero de alumnos reprobados en %s es: %d\n", asignaturas[i], rpb);
                }
            break;

        
            default:
                break;
        }
        printf("Desea seleccionar otra opcion 1.Si/2.No: ");
        scanf("%d",&opc2);
    }while(opc2==1);
    





    return 0;
}
