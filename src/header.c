#include "header.h"
#include "huffman.h"

// APP0
void readAPP0(BitReader *bitReader, JPGImage *image)
{
    // on lit la taille de la section (voir annexe A)
    uint16_t length = readHalf(bitReader);

    if (length < 9)
    {
        printf("Erreur - APP0 invalid : longueur insuffisante.\n");
        image->correct = 0; // non correct
        return;
    }

    length -= 2;

    // On lit 5 octets correspondant à JFIF\0
    char jfif[5];
    for (uint8_t i = 0; i < 5; i++)
    {
        jfif[i] = readByte(bitReader);
        length--;
    }

    if (strcmp(jfif, "JFIF"))
    {
        printf("Erreur - APP0 invalid : type d'application %s non supporté.\n", jfif);
        image->correct = 0; // non correct
        return;
    }

    // On lit la version de l'application
    for (uint8_t i = 0; i < 2; i++)
    {
        if (readByte(bitReader) != 0x01)
        {
            printf("Erreur - APP0 invalid : version d'application non supportée.\n");
            image->correct = 0; // non correct
            return;
        }
        length--;
    }

    // On ignore le reste
    while (length)
    {
        readByte(bitReader);
        length--;
    }
}

// Comment
void readComment(BitReader *bitReader, JPGImage *const image)
{
    uint16_t length = readHalf(bitReader);
    if (length < 2)
    {
        printf("Erreur - COM invalid : longueur insuffisante.\n");
        image->correct = false;
        return;
    }

    unsigned char previous = length ? readByte(bitReader) : 0;
    unsigned char current;
    for (uint16_t i = 0; i < length - 3; ++i)
    {
        current = readByte(bitReader);
        if (previous == FF && current != 0)
        {
            printf("Erreur - contenu du commentaire (un marqueur diff de FF00).\n");
            image->correct = false;
            return;
        }
        previous = current;
    }
}

// Define Quantization Table(s)
void readDQT(BitReader *bitReader, JPGImage *const image)
{
    int32_t length = (int32_t)readHalf(bitReader);
    length -= 2;
    while (length)
    { // Conforme au cas de plusieurs tables de quatisations
        unsigned char info_gene = readByte(bitReader);
        unsigned char precision = (info_gene & HIGH) >> 4;
        unsigned char ID = info_gene & LOW;
        // ID comrise entre 0 et 3
        if (ID > 3)
        {
            printf("Erreur - DQT invalide : Identifiant > 3.\n");
            image->correct = false;
            return;
        }
        length--;
        // Envisager cas 16 TODO
        unsigned char *table = malloc(sizeof(unsigned char) * 64);
        // verifier si malloc a reussi
        if (!table)
        {
            image->correct = false;
            return;
        }
        if (precision != 0 && precision != 1)
        {
            printf("Erreur - DQT invalide : invalide bit precision.\n");
            image->correct = 0;
            return;
        }
        if (precision == 0)
        {
            for (uint8_t i = 0; i < 64; i++)
            {
                table[i] = readByte(bitReader);
            }
            length -= 64;
        }
        else
        {
            for (uint8_t i = 0; i < 64; i++)
            {
                table[i] = readHalf(bitReader);
            }
            length -= 128;
        }
        QuantizationTable *table_DQT = malloc(sizeof(QuantizationTable));
        // verifier si malloc a reussi
        if (!table_DQT)
        {
            image->correct = false;
            free(table);
            return;
        }

        table_DQT->indice = ID;
        table_DQT->table = table;
        image->tablesDQT[ID] = table_DQT;
    }
    if (length != 0)
    {
        printf("Erreur - DQT invalide : longueur de la section dépassée.\n");
        image->correct = false;
        return;
    }
}

// Start of Frame
void readSOF(BitReader *bitReader, JPGImage *const image)
{
    uint16_t length = readHalf(bitReader);
    uint16_t precision_byte = readByte(bitReader);
    length -= 3;
    // Ajouter le cas de la precision 16
    if (precision_byte != 8)
    {
        printf("Erreur - SOF invalide : Precision incorrecte\n");
        image->correct = false;
        return;
    }
    uint16_t hauteur = readHalf(bitReader);
    uint16_t largeur = readHalf(bitReader);
    length -= 4;
    if (hauteur == 0 || largeur == 0)
    {
        printf("Erreur - SOF invalide : largeur et longueur inadequates.\n");
        image->correct = false;
        return;
    }
    image->hauteur = hauteur;
    image->largeur = largeur;
    uint8_t nombre_de_composantes = readByte(bitReader);
    length--;
    if (nombre_de_composantes != 1 && nombre_de_composantes != 3)
    {
        printf("Erreur - SOF invalide : nombre de composantes inadequat.\n");
        image->correct = false;
        return;
    }
    image->nombre_de_composants = nombre_de_composantes;
    uint8_t h;
    uint8_t v;
    uint8_t somme_des_hv = 0;
    for (uint16_t i = 0; i < image->nombre_de_composants; i++)
    {
        uint8_t composant_id = readByte(bitReader);
        uint8_t facteur_generale = readByte(bitReader);
        length -= 2;
        Composant *composant = malloc(sizeof(Composant));
        // verifier si malloc a reussi
        if (!composant)
        {
            image->correct = false;
            return;
        }
        composant->comp_id = composant_id;
        composant->previousDC = 0;
        uint8_t h_i = (facteur_generale & HIGH) >> 4;
        uint8_t v_i = (facteur_generale & LOW);
        somme_des_hv += h_i * v_i;
        if (h_i > 4 || h_i == 0 || v_i > 4 || v_i == 0)
        {
            printf("Erreur - SOF invalide : un facteur d'échantillionnage > 4 \
                ou nul.\n");
            image->correct = false;
            return;
        }
        if (i == 0)
        {
            h = h_i;
            v = v_i;
        }
        else if (h % h_i || v % v_i)
        {
            printf("Erreur - SOF invalide : un facteur \
                    d'échantillonnage de Cb ou Cr ne / pas celui de Y\n");
            image->correct = false;
            return;
        }
        composant->facteur_horizontal = h_i;
        composant->facteur_vertical = v_i;
        composant->tq_id = readByte(bitReader);
        image->components_table[i] = composant;
        length--;
    }
    if (somme_des_hv > 10)
    {
        printf("Erreur - SOF invalide : la somme des facteurs d'échantillionnage > 10.\n");
        image->correct = false;
        return;
    }
    if (length != 0)
    {
        printf("Erreur - SOF invalide : longueur de la section dépassée.\n");
        image->correct = false;
        return;
    }
}

// Define Huffman Table(s)
void readDHT(BitReader *bitReader, JPGImage *const image)
{
    int32_t length = readHalf(bitReader);
    length -= 2;
    while (length > 0)
    { // Conforme au cas de plusieurs tables de Huffman
        unsigned char info_gene = readByte(bitReader);
        unsigned char DC_ou_AC = (info_gene & HIGH) >> 4;
        if (DC_ou_AC != 1 && DC_ou_AC != 0)
        {
            printf("Erreur - DHT invalide\n");
            image->correct = false;
            return;
        }
        bool AC = (bool)DC_ou_AC;
        unsigned char indice = info_gene & LOW;
        // indice comrise entre 0 et 3
        if (indice > 3)
        {
            printf("Erreur - DHT invalide\n");
            image->correct = false;
            return;
        }
        length--;
        // Envisager cas 16 TODO
        unsigned char *longeurs_symboles = malloc(sizeof(unsigned char) * 16);
        // verifier si malloc a reussi
        if (!longeurs_symboles)
        {
            image->correct = false;
            return;
        }
        uint16_t table_length = 0;
        for (uint8_t i = 0; i < 16; i++)
        {
            longeurs_symboles[i] = readByte(bitReader);
            table_length += longeurs_symboles[i];
        }

        if (table_length > 256)
        {
            printf("Erreur - DHT invalide : la somme des longeurs > 256.\n");
            image->correct = false;
            return;
        }
        length -= 16;
        unsigned char *symboles = malloc(sizeof(unsigned char) * table_length);
        // verifier si malloc a reussi
        if (!symboles)
        {
            image->correct = false;
            free(longeurs_symboles);
            return;
        }
        for (uint8_t i = 0; i < table_length; i++)
        {
            symboles[i] = readByte(bitReader);
            length--;
        }

        HuffmanTable *table_Huff = malloc(sizeof(HuffmanTable));
        // verifier si malloc a reussi
        if (!table_Huff)
        {
            image->correct = false;
            free(longeurs_symboles);
            free(symboles);
            return;
        }
        table_Huff->indice = indice;
        table_Huff->AC = AC;
        table_Huff->longeurs_symboles = longeurs_symboles;
        table_Huff->symboles = symboles;
        generation_codes(table_Huff);
        if (table_Huff->codes == NULL)
        {
            image->correct = false;
            free(longeurs_symboles);
            free(symboles);
            free(table_Huff);
            return;
        }

        if (AC)
        {
            image->tablesHuffAC[indice] = table_Huff;
        }
        else
        {
            image->tablesHuffDC[indice] = table_Huff;
        }
    }
    if (length != 0)
    {
        printf("Erreur - DHT invalide : longueur de la section dépassée.\n");
        image->correct = false;
        return;
    }
}

// SOS
void readSOS(BitReader *bitReader, JPGImage *const image)
{
    uint16_t length = readHalf(bitReader);
    length -= 2;
    uint8_t nombre_de_composants = readByte(bitReader);
    length--;
    for (uint8_t i = 0; i < nombre_de_composants; ++i)
    {
        uint8_t composant_id = readByte(bitReader);
        uint8_t huffmanAC_DC = readByte(bitReader);

        length -= 2;

        uint8_t indiceDC = (huffmanAC_DC & HIGH) >> 4;
        uint8_t indiceAC = huffmanAC_DC & LOW;
        if (indiceAC > 3 || indiceDC > 3)
        {
            printf("Erreur - SOS invalide : Huffman_id (AC ou DC) invalide\n");
            image->correct = 0;
            return;
        }

        uint8_t composant_id_courant = 0;
        uint8_t index_courant = 0;
        do
        {
            if (index_courant >= image->nombre_de_composants)
            {
                printf("Erreur - SOS invalide : composant_id non valide.\n");
                image->correct = false;
                return;
            }
            composant_id_courant = image->components_table[index_courant]->comp_id;
            index_courant++;

        } while (composant_id != composant_id_courant);

        image->components_table[index_courant - 1]->huffmanAC_table_id = indiceAC;
        image->components_table[index_courant - 1]->huffmanDC_table_id = indiceDC;
    }
    uint8_t Spect_select_start = readByte(bitReader);
    length--;
    if (Spect_select_start != 0)
    {
        printf("Erreur - SOS invalide : Spectral selection start invalid.\n");
        image->correct = false;
        return;
    }
    uint8_t Spect_selec_end = readByte(bitReader);
    length--;
    if (Spect_selec_end != 63)
    {
        printf("Erreur - SOS invalide : Spectral selection end invalid.\n");
        image->correct = false;
        return;
    }
    uint8_t Approximation_succ = readByte(bitReader);
    length--;
    if (Approximation_succ != 0)
    {
        printf("Erreur - SOS invalide : Successive approximation invalid.\n");
        image->correct = false;
        return;
    }
    if (length != 0)
    {
        printf("Erreur - SOS invalide : longueur de la section dépassée.\n");
        image->correct = false;
        return;
    }
}

// Header Section
void readHeader(BitReader *bitReader, JPGImage *const image)
{
    // first two bytes must be 0xFF, SOI
    unsigned char previous = readByte(bitReader);
    unsigned char current = readByte(bitReader);
    if (previous != 0xFF || current != SOI)
    {
        printf("Erreur : Pas de SOI\n");
        image->correct = false;
        return;
    }
    previous = readByte(bitReader);
    current = readByte(bitReader);

    while (image->correct)
    {
        if (!hasBits(bitReader))
        {
            printf("Format inadequat\n");
            image->correct = false;
            return;
        }
        if (previous != 0xFF)
        {
            printf("Erreur - un marqueur attendu\n");
            image->correct = false;
            return;
        }
        else if (current == APP0)
        {
            // printf("-----Section APP0-----\n");
            readAPP0(bitReader, image);
        }
        else if (current == COM)
        {
            // printf("-----Section COM-----\n");
            readComment(bitReader, image);
        }
        else if (current == DQT)
        {
            // printf("-----Section DQT-----\n");
            readDQT(bitReader, image);
        }
        else if (current == SOS)
        {
            // printf("-----Section SOS-----\n");
            readSOS(bitReader, image);
            break;
        }
        else if (current == SOF0)
        {
            // printf("-----Section SOF0-----\n");
            readSOF(bitReader, image);
        }
        else if (current == DHT)
        {
            // printf("-----Section DHT-----\n");
            readDHT(bitReader, image);
        }
        else if (current == EOI)
        {
            printf("Erreur EOI avant SOS\n");
            image->correct = false;
            return;
        }
        else
        {
            printf("Marqueur inconnue : %X\n", current);
            image->correct = false;
            return;
        }
        previous = readByte(bitReader);
        current = readByte(bitReader);
    }
}

// testreadSOF0
void printSOF0(const JPGImage *image)
{
    // Verifier que readSOF0 fonctionne bien
    printf("-----Info SOF0-----\n");
    uint16_t largeur = image->largeur;
    uint16_t hauteur = image->hauteur;
    uint16_t nombre_de_composant = image->nombre_de_composants;
    printf("la largeur est : ");
    printf("%d\n", largeur);
    printf("La hauteur est : ");
    printf("%d\n", hauteur);
    printf("Le nombre de composants est : ");
    printf("%d\n", nombre_de_composant);
    for (uint8_t i = 0; i < image->nombre_de_composants; i++)
    {
        Composant *composant = image->components_table[i];
        printf("L'ID du composant est : ");
        printf("%d\n", composant->comp_id);
        printf("le facteur horizontal est : ");
        printf("%d\n", composant->facteur_horizontal);
        printf("le facteur vertical est : ");
        printf("%d\n", composant->facteur_vertical);
        printf("L'id de la QT est : ");
        printf("%d\n", composant->tq_id);
    }
}

// testreadDQT
void printDQT(const JPGImage *image)
{
    // Verifier que readDQT fonctionne bien
    printf("---Info DQT-----: \n");
    for (int id = 0; id < 4; id++)
    {
        QuantizationTable *qt = image->tablesDQT[id];
        if (qt == NULL)
            continue;
        // Vérifie si une table a été remplie avec l'ID correspondant
        if (qt->indice != id)
            continue;
        printf("DQT ID: %d\n", qt->indice);
        for (int i = 0; i < 64; i++)
        {
            printf("%d  ", qt->table[i]);
            if ((i + 1) % 8 == 0)
                printf("\n");
        }
        printf("\n");
    }
    printf("FIN print DQT\n");
}

// testreadDHT
void printDHT(const JPGImage *image)
{
    // Verifier que readDHT fonctionne bien
    printf("---Info DHT AC-----: \n");
    for (int id = 0; id < 4; id++)
    {
        HuffmanTable *ht = image->tablesHuffAC[id];
        if (ht == NULL)
            continue;
        // Vérifie si une table a été remplie avec l'ID correspondant
        if (ht->indice != id)
            continue;
        printf("DHT ID: %d\n", ht->indice);
        printf("Longeurs des symboles : \n");
        uint16_t size = 0;
        for (int i = 0; i < 16; i++)
        {
            size += ht->longeurs_symboles[i];
            printf("%d  ", ht->longeurs_symboles[i]);
        }
        printf("\nSymboles : \n");
        printf("size %d\n", size);
        for (int i = 0; i < size; i++)
        {
            printf("%X ", ht->symboles[i]);
        }
        printf("\n");
    }
    printf("---Info DHT DC-----: \n");
    for (int id = 0; id < 4; id++)
    {
        HuffmanTable *ht = image->tablesHuffDC[id];
        if (ht == NULL)
            continue;
        // Vérifie si une table a été remplie avec l'ID correspondant
        if (ht->indice != id)
            continue;
        printf("DHT ID: %d\n", ht->indice);
        printf("Longeurs des symboles : \n");
        uint16_t size = 0;
        for (int i = 0; i < 16; i++)
        {
            size += ht->longeurs_symboles[i];
            printf("%d  ", ht->longeurs_symboles[i]);
        }
        printf("\nSymboles : \n");
        printf("size %d\n", size);
        for (int i = 0; i < size; i++)
        {
            printf("%X ", ht->symboles[i]);
        }
        printf("\n");
    }
    printf("FIN print DHT\n");
}

// testreadSOS
void printSOS(const JPGImage *image)
{
    printf("-----Info SOS-----\n");
    for (uint8_t i = 0; i < image->nombre_de_composants; i++)
    {
        Composant *composant = image->components_table[i];
        if (composant == NULL)
            continue;
        printf("L'ID du composant est : ");
        printf("%d\n", composant->comp_id);
        printf("Huffman AC table id :");
        printf("%d\n", composant->huffmanAC_table_id);
        printf("Huffman DC table id :");
        printf("%d\n", composant->huffmanDC_table_id);
    }
}
