# Sistema de Recomendación Basado en Contenido

Este sistema implementa un modelo de recomendación basado en contenido usando TF-IDF y similitud coseno.

## Compilación

```bash
make
```

## Uso

```bash
./recomendador <archivo_stop_words> <archivo_lemmatizacion> <doc1.txt> [doc2.txt] ...
```

### Parámetros

- `<archivo_stop_words>`: Archivo con palabras de parada (stop words)
- `<archivo_lemmatizacion>`: Archivo con reglas de lematización
- `<doc1.txt> [doc2.txt]...`: Documentos a procesar (al menos uno)

## Ejemplo

```bash
./recomendador stop_words.txt lemmas.txt documents/doc1.txt documents/doc2.txt documents/doc3.txt
```

## Archivos de entrada

1. **stop_words.txt**: Una palabra por línea
2. **lemmatization.txt**: Formato: `palabra lemma` (dos columnas separadas por espacio)
3. **Documentos .txt**: Archivos de texto plano

## Salida

El programa genera:
- Tablas TF-IDF para cada documento (consola y archivo)
- Matriz de similitud coseno entre todos los documentos
- Archivo `resultados.txt` con toda la información
