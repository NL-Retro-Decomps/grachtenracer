# The Grachten Racer decomp website. Deployed by the infra repo from a pinned git ref.
#   docker build --target test .   runs the tests
#   docker build .                 builds the site image
FROM python:3.13-slim AS base
ENV PYTHONDONTWRITEBYTECODE=1 PYTHONUNBUFFERED=1 PIP_NO_CACHE_DIR=1 PIP_DISABLE_PIP_VERSION_CHECK=1
WORKDIR /app
COPY requirements.txt .
RUN pip install -r requirements.txt
COPY grachtenweb ./grachtenweb

FROM base AS test
COPY requirements-dev.txt .
RUN pip install -r requirements-dev.txt
COPY tests ./tests
RUN python -m pytest -q -p no:cacheprovider tests

FROM base AS app
RUN useradd --uid 10001 --no-create-home --shell /usr/sbin/nologin grachten \
 && mkdir -p /data/db /data/backup && chown 10001:10001 /data/db
USER 10001
ENV GRACHTENWEB_DATA=/data
VOLUME /data
EXPOSE 8000
HEALTHCHECK --interval=30s --timeout=5s --start-period=10s \
  CMD ["python", "-c", "import urllib.request,sys; sys.exit(0 if urllib.request.urlopen('http://127.0.0.1:8000/healthz', timeout=4).status == 200 else 1)"]
CMD ["python", "-m", "grachtenweb", "serve"]
