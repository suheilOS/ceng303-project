FROM ubuntu:24.04

# Prevent apt/debconf from pausing for interactive prompts during docker build
ENV DEBIAN_FRONTEND=noninteractive

# Install build tools + libpqxx and clean apt cache to keep image small
RUN apt-get update && apt-get install -y --no-install-recommends \
    g++ \
    cmake \
    make \
    libpqxx-dev \
    libpq-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY CMakeLists.txt .
COPY include/ include/
COPY src/ src/
COPY tests/ tests/

RUN mkdir -p /app/logs \
    && cmake -S . -B build \
    && cmake --build build \
    && cp build/sis /usr/local/bin/sis

# Keep container alive so CLI commands can be run via docker exec
CMD ["sleep", "infinity"]
