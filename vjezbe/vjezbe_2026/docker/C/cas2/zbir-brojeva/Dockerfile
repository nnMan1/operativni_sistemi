#ovo je slika za progam koji sabira dva broja
FROM ubuntu:24.04

RUN apt update 
RUN apt install g++ -y

WORKDIR /app
COPY main.c .

RUN gcc main.c -o main

CMD ./main