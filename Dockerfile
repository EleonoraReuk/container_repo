FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    g++ \
    clang \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY sort1.cpp sort2.cpp build.sh ./

RUN chmod +x build.sh

CMD ["./build.sh"]