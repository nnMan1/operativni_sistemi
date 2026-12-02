FROM ubuntu:24.04

RUN apt update
RUN apt install g++ -y

WORKDIR /app
COPY . .

RUN gcc argumenti.c -o argumenti

ENV ime="Marko"
CMD ["/bin/sh", "-c", "./argumenti $ime"]
