ARG VERSION=22.04

FROM ubuntu:${VERSION} AS kompajliranje

RUN apt update
RUN apt install g++ -y 

ARG GROUP_ID=1000
ARG GROUP_NAME=user
ARG USER_ID=1000
ARG USER_NAME=user

RUN groupadd -g ${GROUP_ID} ${GROUP_NAME} 
RUN useradd -m -g ${GROUP_NAME} -u ${USER_ID} ${USER_NAME}

RUN mkdir -p /app/src
RUN mkdir /app/data

RUN chown -R ${USER_NAME} app
USER ${USER_NAME}

COPY --chown=${USER_NAME}:${GROUP_NAME} . /app/src

WORKDIR /app

RUN gcc src/main.c -o main

ENV IME=Marko

ARG VERSION

RUN echo $VERSION > ubuntu_version.txt

# CMD ["./main", ">", "out.txt"]
# CMD ./main > out.txt
# CMD ["/bin/sh", "-c", "./main $IME "]

# FROM ubuntu:24.04 
# COPY --from=kompajliranje /app/main /main
# CMD ["/main"]

# docker build -t prvi -f prvi.dockerfile --build-arg GROUP_ID=$(id -g) --build-arg USER_ID=$(id -g) --build-arg USER_NAME=$(id -un) --build-arg GROUP_NAME=$(id -gn) . 
