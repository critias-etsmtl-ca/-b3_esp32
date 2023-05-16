#include "sinus_generator.h"

static const char *TAG = "sinus_gen";

static float sine_table[_BUFFER_SIZE];

int icpt=0;

void generate_signal(float *buffer, int length, float freq,int sock)
{
	icpt++;
    memset(buffer, 0, length * sizeof(float));
    for (int i = 1; i < length / 2; i++)
    {
        if(icpt%2==0)buffer[i] = sin(2 * M_PI * i * freq / _SAMPLE_RATE);
        else buffer[i] = cos(2 * M_PI * i * freq / _SAMPLE_RATE);
        buffer[length - i] = buffer[i];
        ESP_LOGI(TAG,"sinus  :  %f \r\n",buffer[i]);
        send(sock, (const char *)&buffer[i], sizeof(buffer[i]), 0);
    }
}




void send_signal(int sock, struct sockaddr *addr, socklen_t addrlen, float *buffer, int length)
{
    for (int i = 0; i < length; i++)
    {
        int16_t sample = (int16_t)(buffer[i] * 32767);
        sendto(sock, &sample, sizeof(sample), 0, addr, addrlen);
    }
}






