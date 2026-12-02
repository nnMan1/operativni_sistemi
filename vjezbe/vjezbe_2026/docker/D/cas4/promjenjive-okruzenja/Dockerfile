ARG VERSION=24.04
FROM ubuntu:24.04

ARG VERSION
ARG USER_NAME=student
ARG USER_ID=1000
ARG GROUP_NAME=student
ARG GROUP_ID=1000

RUN apt update
RUN apt install g++ -y

RUN groupadd -g $GROUP_ID $GROUP_NAME && \
    useradd -m -g $GROUP_ID -u $USER_ID $USER_NAME

RUN mkdir /app /app/data
RUN chown -R ${USER_NAME} /app

USER ${USER_NAME}

WORKDIR  /app
COPY --chown=${USER_NAME}:${GROUP_NAME} main.c .

RUN gcc main.c -o main
CMD ["/bin/sh", "-c", "./main"]