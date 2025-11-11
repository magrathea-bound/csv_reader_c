#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct DataFrame {
    char **headers;
    char ***data;
    int cols;
    int rows;
};

int row_count(FILE *file) {
    int row_num = 0;

    char line[1024];
    while(fgets(line, sizeof(line), file)) {
        row_num++;
    }

    return row_num;
}

int col_count(FILE *file) {
    char line[1024];
    if(!fgets(line, sizeof(line), file)) {
        fclose(file);
        return -2;
    }

    int col_num = 1;
    for(char *p = line; *p; p++) {
        if (*p == ',') col_num++;
    }
    return col_num;
}

struct DataFrame df_headers_init(struct DataFrame df) {

    df.headers = malloc(df.cols * sizeof(char *));
    for(int i = 0; i < df.cols; i++) {
       df.headers[i] = malloc(1024 * sizeof(char)); 
    };
    return df;
}

void df_data_alloc(struct DataFrame *df) {
    df->data = malloc(df->cols * sizeof(char **));
    for(int i = 0; i < df->cols; i++) {
        df->data[i] = malloc(df->rows * sizeof(char *));
    }
    for(int i = 0; i < df->cols; i++) {
        for(int j = 0; j < df->rows; j++) {
            df->data[i][j] = malloc(1024 * sizeof(char));
        }
    }
}

void df_deinit(struct DataFrame *df){
    for(int i = 0;i < df->cols; i++) {
        for(int j = 0; j < df->rows; j++) {
            printf("Freeing: %s\n", df->data[i][j]);
            free(df->data[i][j]);
        }
    }
    for(int i=0; i < df->cols; i++) {
        free(df->data[i]);
    }
    free(df->data);
} 

void df_load_data(struct DataFrame *df, FILE *file) {
    char line[128];
    int i = 0;
    fgets(line, sizeof(line), file);
    while (fgets(line, sizeof(line), file)) {
        int j = 0;
        char *field = strtok(line, ",");
        while (field != NULL) {
            printf("Field: %s\n", field);
            strcpy(df->data[j][i], field);
            field = strtok(NULL, ",");
            j++;
        }
        i++;
        printf("\n");
    }
}

struct DataFrame df_init(FILE *file) {
    
    int cols = col_count(file);
    int rows = row_count(file);
    rewind(file);

    struct DataFrame df;
    df.cols = cols;
    df.rows = rows;
    df_data_alloc(&df);
    df_load_data(&df, file);

    return df;
}

int main(int argc, char *argv[])
{
    //char file_name[128] = argv[1]; 
    //printf("%s\n", argv[1]);
    FILE *file = fopen("data/sample.csv", "r");
    if (!file) return 1;

    struct DataFrame df = df_init(file);
    for(int i = 0; i < 3; i++) {
        printf("Testing: %s %s %s\n", df.data[i][0], df.data[i][1], df.data[i][2]);
    }

    df_deinit(&df);
    fclose(file);
    return 0;
}
