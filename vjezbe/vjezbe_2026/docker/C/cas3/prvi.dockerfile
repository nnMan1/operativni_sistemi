ARG VERSION=24.04
FROM ubuntu:${VERSION} AS build

RUN apt update
RUN apt install g++ -y

ARG GROUP_ID=1000
ARG GROUP_NAME=user
ARG USER_ID=1000
ARG USER_NAME=user

RUN groupadd -g ${GROUP_ID} ${GROUP_NAME} && \
    useradd -m -g ${GROUP_NAME} -u ${USER_ID} ${USER_NAME}

ARG VERSION
RUN mkdir -p /app/src
RUN mkdir /app/data

RUN chown -R ${USER_NAME} /app 
RUN chgrp -R ${GROUP_NAME} /app 

USER $USER_NAME

COPY --chown=$USER_NAME:${GROUP_NAME} . /app/src

WORKDIR /app
RUN echo ${VERSION} > version.txt

RUN gcc --static src/main.c -o main
RUN gcc --static src/zbir.c -o zbir

ENV IME=Marko
ENV PREZIME=Markovic
ENV ULAZ=
ENV PROGRAM=main
ENV VERSION=${VERSION}


# CMD ["/bin/sh", "-c", "./${PROGRAM}"]
# CMD ["/bin/sh", "-c", "./main < src/$ULAZ"]

# # FROM scratch
# # RUN mkdir /app
# COPY --from=build /app/main /main
# # WORKDIR /app
# CMD ["/main"]