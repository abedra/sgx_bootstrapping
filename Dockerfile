FROM ubuntu:26.04

RUN apt-get update -qq \
    && apt-get install -y --no-install-recommends build-essential curl ca-certificates libssl-dev openssl \
    && rm -rf /var/lib/apt/lists/*

RUN cd /tmp \
    && curl -fsSLO https://download.01.org/intel-sgx/sgx-linux/2.31/distro/ubuntu26.04-server/sgx_linux_x64_sdk_2.31.100.1.bin \
    && echo '7250857981a1f6440c80db5b27b91fb9d29df9fa8a5022d6a9be840715282315  sgx_linux_x64_sdk_2.31.100.1.bin' | sha256sum -c - \
    && chmod +x sgx_linux_x64_sdk_2.31.100.1.bin \
    && mkdir -p /opt/intel \
    && cd /opt/intel \
    && printf 'yes\n' | /tmp/sgx_linux_x64_sdk_2.31.100.1.bin \
    && rm /tmp/sgx_linux_x64_sdk_2.31.100.1.bin
