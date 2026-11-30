lint:
	pre-commit run --all-files

test:
	pytest -v tests/

clean:
	rm -r build/ dist/

clean-all: clean
	rm -r *.egg-info/

build-wheel:
	python setup.py bdist_wheel

# In case we want to use tarballs instead of wheels for packaging:
# see: https://stackoverflow.com/questions/31401762/python-packaging-wheels-vs-tarball-tar-gz
build-tar:
	python setup.py sdist

nexus-upload:
	twine upload --repository-url https://nexus.noctuai.com/repository/nct-python/ dist/*
