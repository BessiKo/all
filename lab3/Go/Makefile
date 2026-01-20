COVER_FILE = coverage.out

HTML_REPORT = coverage.html

all: main coverage 

main: main.go
	go build main.go

test:
	go test -v ./... -coverprofile=$(COVER_FILE)

coverage: test
	go tool cover -html=$(COVER_FILE) -o $(HTML_REPORT)

clean:
	@rm -f $(COVER_FILE) $(HTML_REPORT)
