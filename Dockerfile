FROM ubuntu:24.04

# Install development dependencies.
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    curl \
    ca-certificates \
    file \
    && rm -rf /var/lib/apt/lists/*

# Set the working directory.
WORKDIR /workspace

# Start an interactive shell.
CMD ["/bin/bash"]