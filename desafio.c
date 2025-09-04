#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>
int TAMANHO_VETOR;
float vetor [100000+1];

void mostrar(){
	int i;
	for(i=0; i<TAMANHO_VETOR; i++)
		printf("%2.f");
}

float abastece_notas ()
{  
   int i;
   int TAMANHO_VETOR = 100000;
   for (i=0; i<=TAMANHO_VETOR; i++){
   
      do 
      {
         vetor[i] = rand()%11;// + rand()%10*0.23;
      }
      while ( vetor[i] > 10 );
      }
    return(vetor[100000+1]);
}

void troca (float *A, float *B) 
{
  float aux = *A; 
  *A = *B; 
  *B = aux;
} 
/* Considerando que heap é um array e que a posição de um nó é i, a posição do seu filho da esquerda será (i * 2 + 1). */
int esquerdo(int i) 
{
  return (2*i+1);
}

/* Considerando que heap é um array e que a posição de um nó é i, a posição do seu filho da direita será (i * 2 + 1) + 1. */
int direito(int i) 
{
  return (2*i+2);
}

/* Considerando que heap é um array e que a posição de um nó é i, a posição do seu pai será (i - 1) / 2. */
int pai(int i) 
{
  return ( (i-1)/2 );
}

void heap_sort	(float * vetor)
{   
    int i, atual;

    for(i=TAMANHO_VETOR-1; i>0; i--)   /* percorre da última até a penúltima posição do vetor */
    {   /* (se todas as posições até a penúltima estiverem ordenadas, a última também estará) */
        troca(  &vetor[0], &vetor[i]  );       /* troca a posição corrente do heap com a raiz */
        
        /* i não pertence mais ao vetor */
        /* (o vetor vai diminuindo de tamanho, pois a última posição CERTAMENTE terá o maior valor) */
        
        /* ajusta o heap */
        atual = 0;
        while ( direito(atual) <= (i-1)                                       /* Enquanto tiver 2 filhos                                  */
                &&                                                                       /* E                                                                    */
	( vetor[atual] < vetor[esquerdo(atual)] ||     /* o pai for menor que um dos dois filhos...     */
                 vetor[atual] < vetor[direito(atual)] ) )
        {   /*...troca o pai com o maior dos filhos */
            if ( vetor[esquerdo(atual)] > vetor[direito(atual)] )
            {
               troca(  &vetor[atual], &vetor[esquerdo(atual)]  ); /*troca o atual com o filho esquerdo*/
               atual = esquerdo(atual);
            } 
            else 
            {
                troca(  &vetor[atual], &vetor[direito(atual)]  ); /*troca o atual com o filho direito*/
                atual = direito(atual);
            }
        }
        /* Verificar se sobrou um filho (esquerdo) maior que o atual */
        if ( esquerdo(atual) <= i-1 && vetor[atual] < vetor[esquerdo(atual)] )
        {
            troca(  &vetor[atual], &vetor[esquerdo(atual)]  ); /*troca o atual com o filho esquerdo*/
            atual = esquerdo(atual);
        }
    }
}
/*merge*/
void merge(float *vetor, int inicio, int meio, int fim)
{
	int tamEsq, tamDir, i, idxDir, idxEsq;
	float *vetor_Esq;
	float *vetor_Dir;
	
	tamEsq = meio - inicio + 1;
	tamDir = fim - meio;
	
	vetor_Esq = (float *) malloc( tamEsq * sizeof (float));
	if (vetor_Esq == NULL)
	{
		printf("malloc devolveu NULL\n");
		getch();
		exit(EXIT_FAILURE);
	}
	
	vetor_Dir = (float *) malloc( tamDir * sizeof (float));
	if (vetor_Esq == NULL)
	{
		printf("malloc devolveu NULL\n");
		getch();
		exit(EXIT_FAILURE);
	}
	
	for(i=0; i<tamEsq; i++) 
	{
		vetor_Esq[i] = vetor[inicio+i];
	}
	for(i=0; i<tamDir; i++)
	{
		vetor_Dir[i] = vetor[meio+1+i];		
	}
	
	idxEsq =0;
	idxDir = 0;
	
	for( i=inicio; i<=fim; i++)
	{
		if(idxEsq < tamEsq)
		{
			if(idxDir< tamDir)
			{
				if (vetor_Esq[idxEsq]< vetor_Dir[idxDir])
				{
					vetor[i] = vetor_Esq[idxEsq++];
				}
				else
				{
					vetor[i] = vetor_Dir[idxDir++];	
				}
			}
			else
			{
					vetor[i] = vetor_Esq[idxEsq++]; 	
			}
		}
		else
		{
			vetor[i] = vetor_Dir[idxDir++];					
		}
	}
	free(vetor_Esq);
	free(vetor_Dir);
}

void merge_sort (float * vetor, int inicio, int fim) 
{
  int  meio;
  if ( inicio < fim )
  {
    meio = (inicio + fim) / 2;        /*calcula o meio                        */
    merge_sort (vetor, inicio, meio); /*ordena o subvetor esquerdo            */
    merge_sort (vetor, meio+1, fim ); /*ordena o subvetor direito             */
    merge (vetor, inicio, meio, fim); /*funde os subvetores esquerdo e direito*/
  }
}
/*Quick*/

int particiona (float * vetor, int ini, int pivo) 
{    
    int   i;
    int   p_maior = ini; /* a posição do maior é a do início do vetor */    
    
    for ( i=ini; i<pivo; i++ ) /* percorre o vetor da posição ini até a do pivô */
    {        
       if ( vetor[i] < vetor[pivo] ) /*se o elemento da posição atual for menor que o pivô...*/
       {            
            troca(  &vetor[i], &vetor[p_maior] ); /*...troca o atual com o maior */
            p_maior++; /* o maior avança uma posição */
       }    
   }     
   /* percorrido o vetor, o pivô troca de posição com a do maior elemento... */
   troca(  &vetor[p_maior], &vetor[pivo] ); 
   return p_maior; /* ... e o maior elemento passa a ser o novo pivô */ 
}
void quick_sort	(float * vetor, int ini, int fim) 
{    
   int pivo;
   if ( ini<fim ) /* Caso base */ 
   {        
        pivo = particiona ( vetor, ini, fim ); /* Particiona o vetor*/ 
        quick_sort( vetor, ini,    pivo-1 );    /* Ordena do início do vetor até antes do pivô */
        quick_sort( vetor, pivo+1, fim);      /* Ordena desde após o pivô até o fim do vetor */
   } 
}
int main()
{
	int inicio,fim,ini,pivo;
	merge_sort(vetor,inicio, fim);
	heap_sort(vetor);
	quick_sort(vetor,ini,pivo);
	getch();
	return 0;
}
