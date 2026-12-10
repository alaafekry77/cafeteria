FROM python:3.12-slim

# g++ is needed to build the C++ engine
RUN apt-get update && apt-get install -y --no-install-recommends g++ \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .
RUN mkdir -p build && g++ -std=c++17 -O2 engine/main.cpp -o build/engine

# Hosting platforms pass PORT; 7860 is the Hugging Face Spaces default
ENV HOST=0.0.0.0 PORT=7860
EXPOSE 7860
CMD ["python", "-u", "server.py"]
