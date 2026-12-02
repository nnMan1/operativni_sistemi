FROM ubuntu:24.04

RUN apt update
RUN apt install g++ -y

RUN mkdir /app

WORKDIR  /app
COPY main.c .

RUN gcc main.c -o main
CMD ["/bin/sh", "-c", "./main > data/izlaz.txt && cp data/* backup/"]