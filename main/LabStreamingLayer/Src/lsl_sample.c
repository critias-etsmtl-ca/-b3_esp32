#include "../Inc/lsl_sample.h"

/**
 * @brief Détermine le format de données correspondant à une taille de données donnée (en octets).
 *
 * La fonction `define_format()` prend en entrée une taille de données en octets `data_size_byte` et renvoie un code de format correspondant.
 * Les codes de format sont définis comme suit :
 *   - 0 : Format indéfini (undefined).
 *   - 1 : Format float_32 (float 32 bits).
 *   - 2 : Format double_64 (double 64 bits).
 *   - 5 : Format int_16 (entier signé 16 bits).
 *   - 6 : Format int_8 (entier signé 8 bits).
 *
 * @param data_size_byte La taille des données en octets.
 * @return Le code de format correspondant.
 */
char define_format (unsigned int data_size_byte){ 
	char format;
	
	switch (data_size_byte){
		case 1 : //char
			format = 6;
			break;
		case 2 : //int_16
			format = 5;
			break;
		case 4 :  // float_32
			format = 1;
			break;
		case 8 : //double
			format = 2;
			break;
			
		default : //undefined
			format = 0;
	}
	
	return format;
}

/**
 * @brief Convertit le format de données en chaîne de caractères.
 *
 * La fonction `define_format_str()` prend en entrée une taille de données en octets `data_size_byte` et une chaîne de caractères `format_str` pour stocker le format de données sous forme de chaîne.
 * Les formats de données sont définis comme suit :
 *   - "undefined" : Format indéfini.
 *   - "float32" : Format float_32 (float 32 bits).
 *   - "double64" : Format double_64 (double 64 bits).
 *   - "int16" : Format int_16 (entier signé 16 bits).
 *   - "int8" : Format int_8 (entier signé 8 bits).
 *
 * @param data_size_byte La taille des données en octets.
 * @param format_str La chaîne de caractères où stocker le format de données.
 */
void define_format_str (unsigned int data_size_byte, char *format_str){ 
	
	switch (data_size_byte){
		case 1 : //char
			strcpy(format_str,"int8");
			break;
		case 2 : //int_16
			strcpy(format_str,"int16");
			break;
		case 4 :  // float_32
			strcpy(format_str,"float32");
			break;
		case 8 : //double
			strcpy(format_str,"double64");
			break;
			
		default : //undefined
			strcpy(format_str,"undefined");
	}
	
}

/**
 * @brief Initialise le FIFO (First-In-First-Out) d'échantillons avec une taille donnée.
 *
 * La fonction `Init_Sample_Fifo()` initialise un FIFO d'échantillons (`lsl_sample_fifo_t`) avec un tampon d'échantillons de taille `size`.
 * Le FIFO est utilisé pour stocker et gérer les échantillons reçus en continu.
 *
 * @param fifo Un pointeur vers la structure du FIFO.
 * @param lsl_sample_buffer Un pointeur vers le tampon d'échantillons.
 * @param size La taille du tampon d'échantillons.
 */
void Init_Sample_Fifo(lsl_sample_fifo_t *fifo, lsl_sample_t *lsl_sample_buffer, size_t size){
	fifo->lsl_sample_buffer = lsl_sample_buffer;
	fifo->size = size;
	fifo->index_get       = 0;
    fifo->index_put       = 0;
    fifo->sample_filled     = 0;	
}

/**
 * @brief Remet à zéro le FIFO d'échantillons.
 *
 * La fonction `RAZ_Sample_Fifo()` réinitialise le FIFO d'échantillons, en remettant à zéro les compteurs et les indicateurs.
 * Cela permet de vider le FIFO et de le préparer pour un nouvel usage.
 *
 * @param fifo Un pointeur vers la structure du FIFO.
 */
void RAZ_Sample_Fifo(lsl_sample_fifo_t *fifo)
{
      fifo->index_get       = 0;
      fifo->index_put       = 0;
      fifo->sample_filled     = 0;
}

/**
 * @brief Ajoute un échantillon dans le FIFO.
 *
 * La fonction `PutInFifo()` ajoute un échantillon (`lsl_sample_t`) dans le FIFO.
 * Si le FIFO est plein, l'échantillon ne sera pas ajouté.
 *
 * @param fifo Un pointeur vers la structure du FIFO.
 * @param lsl_sample L'échantillon à ajouter dans le FIFO.
 */
void PutInFifo(lsl_sample_fifo_t *fifo, lsl_sample_t lsl_sample)
{
       if(fifo->sample_filled < fifo->size){
            
            fifo->lsl_sample_buffer[fifo->index_put] = lsl_sample;
            if(fifo->index_put >= (fifo->size-1)){ 
                  fifo->index_put = 0;
            }else{
                  fifo->index_put++;
            }
            fifo->sample_filled++;
            
      }
      
}

/**
 * @brief Récupère un échantillon du FIFO.
 *
 * La fonction `GetFromFifo()` récupère un échantillon (`lsl_sample_t`) du FIFO.
 * Si le FIFO est vide, l'échantillon renvoyé sera indéterminé.
 *
 * @param fifo Un pointeur vers la structure du FIFO.
 * @return L'échantillon récupéré du FIFO.
 */
lsl_sample_t GetFromFifo(lsl_sample_fifo_t* fifo)
{
  	lsl_sample_t lsl_sample;
      
	if(fifo->sample_filled > 0){
            
		lsl_sample = fifo->lsl_sample_buffer[fifo->index_get];
 	    fifo->sample_filled--;
        if(fifo->index_get >= (fifo->size-1)){
            fifo->index_get = 0;
        }
		else{
            fifo->index_get++;
        }
    }
      return lsl_sample;
}
