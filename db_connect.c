#include <stdio.h>
#include <stdlib.h>
#include "db_connect.h"

MYSQL *conn = NULL;

void connectDB()
{
    conn = mysql_init(NULL);

    if(conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        exit(1);
    }

    if(mysql_real_connect(conn,
        "localhost",
        "root",
        "van@2505",
        "inventory_db",
        3306,
        NULL,
        0) == NULL)
    {
        printf("Connection failed: %s\n",
               mysql_error(conn));

        mysql_close(conn);
        exit(1);
    }

    printf("Database connected successfully!\n");
}

void closeDB()
{
    if(conn != NULL)
    {
        mysql_close(conn);
        conn = NULL;
    }
}