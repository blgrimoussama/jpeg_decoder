## Autheurs

- [@Mohammed-amine JELLIL](https://gitlab.ensimag.fr/jellilm)
- [@Oussama BLGRIM](https://gitlab.ensimag.fr/blgrimo)
- [@Hamza HARRARI](https://gitlab.ensimag.fr/harrarih)

## Architecture du code
- Division en plusieurs modules
    - header.c  
	    - IN &nbsp;&nbsp;&nbsp;: [filename *]  
	    - OUT : [Extraction des élements nécessaires à la struct JPGIMAGE | image.correct = false et return NULL]	 
	   ```
        > vérification des entêtes nécessaires au format JPEG , de leurs longueurs et de leur contenu.
  	    > extraction des données du header tout en les stockant dans la struct JPGIMAGE.
  	      > APP0 (on ignore son contenu)
  	      > COM (on ignore son contenu)
  		    > SOF
  		    > DHT 
  		    > DQT
  		    > Start Of Scan 
  		    > EOI 
        ```

    - huffman.c
      - IN : uint16_t block[64] vide.
      - OUT : uint16_t block[64] rempli avec les coefficients DC et AC décodés | -1.// -1 si erreur lors du calcul des coefficients.
      ```
    	> décode le bitstream.
    	> utilisation de la fonction generation_codes qui genère les codes de Huffman.
    	> utilisation de la fonction Magnitude pour lire le bon nombre de bits et récupérer les valeurs des coefficients DC/AC.
    	> remplissage du uint16_t block[64].
    	 ```
    	 
    - IDCT.c
      - IN : [Bloc_16] *bloc contenant les coefficients fréquentielles AC/DC.
      - OUT : [Bloc] *bloc_final contenant les informations spatiales AC/DC.
      ```
    	> Utilisation de la transformation en cosinus discète inverse.(IDCT naïve)
    	> Amélioration en utilisant l'algorithme de Loeffler.
    	 ```
    	 
    - IQZZ.c
      - IN : [uint16_t] *bloc_freq.
      - OUT : [Bloc_16] *bloc contenant les coefficients AC/DC zigzagés inversement.
      ```
    	> Procède à la quantization inverse.
    	> Met en place le zig-zig inverse.
    	 ```
    	 
    - MCU.c
      - IN : [JPGImage *const] image.
      - OUT : [Bloc] ***MCU .
      ```
    	> Fournit en sortie une MCU contenant les valeurs spatiales zigzagés inversement.
    	> Prise en compte de l'Upsampling.
    	 ```
    	 
    - UPsampling.c
      - IN : [Bloc] *** MCU et [JPGimage *const] image .
      - OUT : [Bloc] ***MCU échantillonnée covenablement.
      ```
      > procède à l'étirement des valeurs des pixels de l'image.
    	> Procède à l'échantillonnage vertical,horizontal ou vertical et horizontal selon des conditions bien précises.
    	 ```
    	 
    - YCbCr_to_RGB.c
      - IN : [JPGImage] *const image.
      - OUT : [int] // EXIT_SUCCESS=0 pas d'erreur lors de l'exécution d'une fonction.
      ```
    	> Calcule les composantes R,G et B à partir des composantes Y, Cb et Cr.
    	 ```
    	 
    - write_ppm.c
      - IN : [JPGImage] *const image.
      - OUT : [int] // EXIT_SUCCESS=0 pas d'erreur lors de l'exécution d'une fonction.
      ```
    	> Procède à l'écriture d'un fichier ppm.
    	

## Diagramme de Gantt

![Diagramme de Gantt](./Diagramme de Gantt.png?raw=true)
