FROM --platform=linux/amd64 nvidia/cuda:12.2.0-base-ubuntu22.04 AS builder
ENV DEBIAN_FRONTEND=noninteractive
SHELL ["/bin/bash","-c"]

RUN apt-get update && apt-get install -y --no-install-recommends \
    cmake build-essential git wget \
    libxerces-c-dev libexpat1-dev libx11-dev libxmu-dev libxi-dev libgl1-mesa-dev \
    && apt-get clean && rm -rf /var/lib/apt/lists/*

ENV G4_VERSION=11.3.2
WORKDIR /tmp
RUN wget -q https://gitlab.cern.ch/geant4/geant4/-/archive/v${G4_VERSION}/geant4-v${G4_VERSION}.tar.gz && \
    tar -xzf geant4-v${G4_VERSION}.tar.gz && rm geant4-v${G4_VERSION}.tar.gz

WORKDIR /tmp/geant4-v${G4_VERSION}
RUN cmake -S . -B build \
    -DCMAKE_INSTALL_PREFIX=/usr/local/geant4 \
    -DGEANT4_INSTALL_DATA=ON \
    -DGEANT4_USE_QT=OFF \
    -DGEANT4_USE_OPENGL_X11=OFF \
    -DGEANT4_BUILD_MULTITHREADED=ON && \
    cmake --build build -j$(nproc) && cmake --install build && \
    cd /tmp && rm -rf /tmp/geant4-v${G4_VERSION}

WORKDIR /app
COPY ./CMakeLists.txt ./
COPY ./src ./src
COPY ./include ./include
RUN source /usr/local/geant4/bin/geant4.sh && \
    mkdir build && cd build && cmake .. && make -j$(nproc)

FROM --platform=linux/amd64 nvidia/cuda:12.2.0-runtime-ubuntu22.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    libxerces-c3.2 libexpat1 libx11-6 libxmu6 libxi6 libgl1 curl unzip && \
    curl "https://awscli.amazonaws.com/awscli-exe-linux-x86_64.zip" -o "awscliv2.zip" && \
    unzip awscliv2.zip && ./aws/install && rm -rf awscliv2.zip aws && \
    apt-get clean && rm -rf /var/lib/apt/lists/*

COPY --from=builder /usr/local/geant4 /usr/local/geant4
RUN echo "source /usr/local/geant4/bin/geant4.sh" >> /etc/profile.d/geant4.sh
WORKDIR /app
COPY --from=builder /app/build/VegaSim .
COPY ./macros ./macros

ENTRYPOINT ["/bin/bash","-c","source /etc/profile.d/geant4.sh && exec ./VegaSim \"$@\""]
