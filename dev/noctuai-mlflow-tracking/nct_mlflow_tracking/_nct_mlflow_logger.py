import logging

LOGGER = logging.getLogger("nct_mlflow")
LOGGER.setLevel(logging.INFO)
ch = logging.StreamHandler()
ch.setLevel(logging.INFO)
ch.setFormatter(logging.Formatter("[%(asctime)s %(levelname)s nct_mlflow] %(message)s"))
LOGGER.addHandler(ch)
