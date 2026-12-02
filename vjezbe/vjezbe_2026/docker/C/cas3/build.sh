docker build -t prvi -f prvi.dockerfile \
    --build-arg VERSION=22.04 \
    --build-arg GROUP_ID=$(id -g) \
    --build-arg GROUP_NAME=$(id -gn) \
    --build-arg USER_ID=$(id -u) \
    --build-arg USER_NAME=$(id -un) \
    .