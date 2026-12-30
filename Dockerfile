FROM gcc:13-bookworm AS engine
WORKDIR /src
COPY src ./src
COPY tests ./tests
RUN g++ -std=c++17 -O2 -static src/main.cpp -o /twistcube && g++ -std=c++17 -O2 -Isrc tests/tests.cpp -o /t && /t

FROM node:22-bookworm-slim AS web
WORKDIR /web
COPY frontend/package.json ./
RUN npm install
COPY frontend ./
RUN npm run build

FROM python:3.12-slim-bookworm
WORKDIR /app/backend
COPY backend/requirements.txt ./
RUN pip install --no-cache-dir -r requirements.txt
COPY backend/app ./app
COPY --from=web /web/dist /app/frontend/dist
COPY --from=engine /twistcube /usr/local/bin/twistcube
ENV TWISTCUBE_BIN=/usr/local/bin/twistcube
USER 1000
HEALTHCHECK --interval=30s --timeout=5s --start-period=10s CMD python -c "import os,urllib.request; urllib.request.urlopen('http://127.0.0.1:%s/api/health' % os.getenv('PORT','8000'))"
CMD ["sh","-c","exec uvicorn app.main:app --host 0.0.0.0 --port ${PORT:-8000}"]
