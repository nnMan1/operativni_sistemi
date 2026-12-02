FROM ubuntu:24.04

RUN apt update
RUN apt install g++ -y

WORKDIR /app
COPY argumenti.c .

RUN gcc argumenti.c -o argumenti

CMD ["./argumenti"]