FROM alpine:3.20
COPY qemu/ /qemu/
COPY conf/ /conf/
COPY entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh /qemu/*
ENTRYPOINT ["/entrypoint.sh"]
