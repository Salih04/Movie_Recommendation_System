# Movie Recommendation System

Two small movie recommenders over the same `movies.csv`. The Python version ranks movies by text similarity of genres and title. The C++ version lists movies that have exactly the same genre string. They are independent: they share only the data file. This is coursework.

```mermaid
flowchart TD
    CSV["data/movies.csv<br/>9,742 movies"] --> PY["Python:<br/>TF-IDF on genres<br/>and title"]
    CSV --> CP["C++:<br/>same genre<br/>string"]
    PY --> PO["Top 5 by<br/>cosine similarity"]
    CP --> CO["First 10 matches,<br/>alphabetical"]
```

## What it does

**Python** (`Python_Version/generate_recommendations.py`). It joins each movie's genres and title into one text, turns all of them into TF-IDF vectors (scikit-learn), and prints the five movies most similar to the title you pass in. Because the title is part of the text, words in the name count as much as genres. For `Toy Story (1995)` my run printed:

```txt
Toy Story 2 (1999)
Toy Story 3 (2010)
Toy, The (1982)
Toy Soldiers (1991)
NeverEnding Story, The (1984)
```

**C++** (`Cpp_Version/`). It loads the CSV into a `std::map` keyed by title and returns up to 10 other movies whose genre string is identical to the chosen movie's. There is no similarity score. The CSV path and the title come from the command line and default to `data/movies.csv` and `Toy Story (1995)`.

## Run it

Python, from the folder that contains `data/` (the CSV path is relative):

```bash
pip install pandas scikit-learn
cd movie_recommendation_system
python Python_Version/generate_recommendations.py "Toy Story (1995)"
```

I ran this with Python 3.13, pandas 3.0.5 and scikit-learn 1.9.1. The `launch.json` file is only a VS Code launch configuration that passes the title as an argument.

C++, from the same folder (it needs a C++ compiler such as g++):

```bash
g++ -O2 -o recommender Cpp_Version/main.cpp Cpp_Version/recommender.cpp
./recommender                                  # defaults: data/movies.csv, "Toy Story (1995)"
./recommender data/movies.csv "Heat (1995)"    # your own CSV path and title
```

The program prints one `Loading movie:` debug line per row first, then the result. For the default run the result is:

```txt
Recommendations for Toy Story (1995) : 
 - Antz (1998)
 - Asterix and the Vikings (Astérix et les Vikings) (2006)
 - Moana (2016)
 - Shrek the Third (2007)
 - The Good Dinosaur (2015)
 - Toy Story 2 (1999)
 - Turbo (2013)
```

I built it with g++ and ran it with the default arguments, with `Heat (1995)`, and with a missing CSV path (it prints `Cannot open CSV file` and exits with code 1). An unknown movie title prints `Movie not found`.

## Limitations

- **C++ parses the CSV by splitting on commas.** 2,080 rows have a quoted title that contains a comma, for example `Toy, The (1982)`, and these are read wrongly. It also prints one debug line per movie while loading, and a recommendation is simply the first same-genre titles in alphabetical order.
- **Python stops with an `IndexError` if the title is not in the data**, and it needs the exact title including the year.
- **No tests and no measure of recommendation quality.** I only checked that both programs run and give plausible output.
- **The source of `movies.csv` is not stated** in this repository. Check where it came from and its terms before reusing it.

## What I would do next

1. Read the CSV with a proper parser in C++, remove its debug output, and print a clear message for an unknown title in the Python version.
2. Compare the two outputs on a few movies, and try genres without the title text in the Python version.

## Context

Coursework from September to October 2024. The Python version is by Salih Camcı. The C++ version is by Yaman Karakoca.
