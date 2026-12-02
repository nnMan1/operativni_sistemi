FROM ubuntu:24.04 AS build

RUN apt update
RUN apt install g++ -y

RUN mkdir /app /app/data

WORKDIR  /app
COPY main.c .

RUN gcc --static main.c -o main

FROM alpine

RUN mkdir /app
COPY --from=build /app/main /app/main

WORKDIR /app
ENV OUT_PATH="izlaz.txt"

CMD ["/bin/sh", "-c", "./main > $OUT_PATH"]