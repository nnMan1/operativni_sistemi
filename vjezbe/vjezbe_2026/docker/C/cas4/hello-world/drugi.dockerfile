FROM ubuntu:22.04

RUN apt update 
RUN apt install g++ -y

ARG USER_NAME=student
ARG USER_ID=1000
ARG GROUP_NAME=student
ARG GROUP_ID=1000

RUN groupadd -g $GROUP_ID $GROUP_NAME && \
    useradd -m -g $GROUP_ID -u $USER_ID $USER_NAME

RUN mkdir /app

WORKDIR /app
COPY sistemske.c .

RUN chown -R $USER_NAME /app
USER ${USER_NAME}

RUN gcc sistemske.c -o sistemske
