
#include <stdio.h>
#include <string.h>

void crcDivision(char data[], char generator[],
                 int dataLen, int genLen)
{
    int i, j;

    for (i = 0; i <= dataLen - genLen; i++)
    {
        if (data[i] == '1')
        {
            for (j = 0; j < genLen; j++)
            {
                data[i + j] =
                    (data[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }
}

int main()
{
    char generator[50], message[100];
    char temp[150], received[150];

    int msgLen, genLen, i, error = 0;
    int receivedLen;

    printf("Enter the generation polynomial:\n");
    scanf("%49s", generator);

    genLen = strlen(generator);

    if (genLen < 2)
    {
        printf("Invalid generator polynomial\n");
        return 1;
    }

    printf("Generator polynomial is: %s\n", generator);

    printf("Enter the message:\n");
    scanf("%99s", message);

    msgLen = strlen(message);

    // Append zeros to the message
    strcpy(temp, message);

    for (i = 0; i < genLen - 1; i++)
    {
        temp[msgLen + i] = '0';
    }

    temp[msgLen + genLen - 1] = '\0';

    printf("\nMessage polynomial appended with zeros:\n");
    printf("%s\n", temp);

    // Perform CRC division
    crcDivision(temp, generator, strlen(temp), genLen);

    // Extract checksum
    printf("Checksum (remainder):\n");

    for (i = msgLen; i < msgLen + genLen - 1; i++)
    {
        printf("%c", temp[i]);
    }

    // Append checksum to original message
    for (i = 0; i < genLen - 1; i++)
    {
        message[msgLen + i] = temp[msgLen + i];
    }

    message[msgLen + genLen - 1] = '\0';

    printf("\n\nMessage with checksum appended:\n");
    printf("%s\n", message);

    // Receive the transmitted message
    printf("\nEnter the received message:\n");
    scanf("%149s", received);

    receivedLen = strlen(received);

    if (receivedLen < genLen)
    {
        printf("Invalid received message\n");
        return 1;
    }

    // Perform CRC checking
    strcpy(temp, received);

    crcDivision(temp, generator, receivedLen, genLen);

    // Check remainder
    for (i = receivedLen - genLen + 1; i < receivedLen; i++)
    {
        if (temp[i] != '0')
        {
            error = 1;
            break;
        }
    }

    if (error == 0)
    {
        printf("Received polynomial is error-free\n");
    }
    else
    {
        printf("Received polynomial contains error\n");
    }

    return 0;
}
