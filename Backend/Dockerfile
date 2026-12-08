FROM debian:bookworm-slim

RUN apt-get update && apt-get install -y --no-install-recommends \
    g++ make libssl-dev nlohmann-json3-dev ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY Backend/ /app/Backend/
RUN g++ -std=c++17 -O2 -Wall -Wextra \
    /app/Backend/main.cpp \
    /app/Backend/LinkedList.cpp \
    /app/Backend/Queue.cpp \
    /app/Backend/Stack.cpp \
    /app/Backend/Persistence.cpp \
    /app/Backend/Security.cpp \
    /app/Backend/AuthManager.cpp \
    /app/Backend/ActivityManager.cpp \
    /app/Backend/ItemManager.cpp \
    /app/Backend/ClaimManager.cpp \
    /app/Backend/UndoManager.cpp \
    /app/Backend/ApiServer.cpp \
    -o /app/campus-lost-found-server -lssl -lcrypto -pthread

COPY deploy/backend-entrypoint.sh /app/backend-entrypoint.sh
RUN chmod +x /app/backend-entrypoint.sh
ENV HOST=0.0.0.0
ENV DATA_DIR=/var/data
EXPOSE 8080
ENTRYPOINT ["/app/backend-entrypoint.sh"]
