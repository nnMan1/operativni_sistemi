FROM ubuntu:24.04

RUN apt update
RUN apt install g++ -y

WORKDIR /app
COPY zbir.c .

RUN gcc zbir.c -o zbir

ENTRYPOINT ["./zbir"]
CMD ["1", "5"]